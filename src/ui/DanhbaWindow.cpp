#include "DanhBaWindow.h"
#include "NguoiDung.h"
#include "QuanLyDanhBa.h"
#include "ThanhPho.h"

using std::string;

static string cheMaDinhDanh(const string& dd)
{
    if (dd.empty()) return "";
    if (dd.length() <= 6) return "******";
    return dd.substr(0, 3) + "****" + dd.substr(dd.length() - 3);
}

static bool chiChuaChuSo(const QString& s)
{
    if (s.isEmpty()) return false;
    for (int i = 0; i < s.size(); i++) if (s[i] < '0' || s[i] > '9') return false;
    return true;
}

static QLineEdit* taoInput(const QString& placeholder)
{
    QLineEdit* edit = new QLineEdit();
    edit->setPlaceholderText(placeholder);
    return edit;
}

static void dienDongBang(QTableWidget* tbl, int row, const QStringList& cols, const QColor* bg = nullptr)
{
    for (int c = 0; c < cols.size(); c++) {
        QTableWidgetItem* item = new QTableWidgetItem(cols[c]);
        if (bg) item->setBackground(*bg);
        tbl->setItem(row, c, item);
    }
}

// ==================== DANHBAWINDOW (LOP CHA) ====================
DanhBaWindow::DanhBaWindow(NguoiDung* user, QWidget *parent)
    : QMainWindow(parent), currentUser(user), isLoggingOut(false) {}

DanhBaWindow::~DanhBaWindow() { delete currentUser; }

void DanhBaWindow::khoiTao()
{
    thietLapGiaoDienChung();
    thietLapChucNangRieng();
    taiDanhSachTinh();
}

ThanhPho* DanhBaWindow::getTinhHienTai() const
{
    if (cbTinh->count() == 0) return nullptr;
    return QuanLyDanhBa::getInstance().timThanhPho(cbTinh->currentText().toStdString());
}

bool DanhBaWindow::kiemTraHopLe(const QStringList& fields, const QString& thongBaoThieu)
{
    for (const QString& f : fields) {
        if (f.isEmpty()) {
            QMessageBox::warning(this, "Thieu thong tin", thongBaoThieu);
            return false;
        }
        if (f.contains("|")) {
            QMessageBox::warning(this, "Khong hop le", "Thong tin nhap khong duoc chua ky tu '|'.");
            return false;
        }
    }
    return true;
}

void DanhBaWindow::capNhatNhanDinhDanh(int index, QLabel* lbl, QLineEdit* txt)
{
    lbl->setText(index == 0 ? "So CCCD:" : "Ma so thue:");
    txt->setPlaceholderText(index == 0 ? "Nhap so CCCD" : "Nhap ma so thue");
}

void DanhBaWindow::thietLapGiaoDienChung()
{
    resize(980, 680);
    QWidget *centralWidget = new QWidget(this);
    mainLayout = new QVBoxLayout(centralWidget);

    QHBoxLayout *authLayout = new QHBoxLayout();
    QString ten  = currentUser ? QString::fromStdString(currentUser->getTenDangNhap()) : "User";
    QString role = currentUser ? QString(currentUser->getVaiTro()) : "USER";
    QPushButton *btnDangXuat = new QPushButton("Dang Xuat / Doi Tai Khoan");
    authLayout->addWidget(new QLabel("Nguoi dung: <b>" + ten + "</b> | Vai tro: <b>" + role + "</b>"), 1);
    authLayout->addWidget(btnDangXuat);
    mainLayout->addLayout(authLayout);

    topLayout = new QHBoxLayout();
    cbTinh = new QComboBox();
    QPushButton *btnSapXep  = new QPushButton("Sap Xep");
    QPushButton *btnThongKe = new QPushButton("Thong Ke");
    topLayout->addWidget(new QLabel("Tinh/TP:"));
    topLayout->addWidget(cbTinh, 1);
    topLayout->addWidget(btnSapXep);
    topLayout->addWidget(btnThongKe);
    mainLayout->addLayout(topLayout);

    QHBoxLayout *searchLayout = new QHBoxLayout();
    txtTimKiem = taoInput("Nhap so duoi can tim");
    QPushButton *btnTimKiem = new QPushButton("Tim Kiem");
    searchLayout->addWidget(txtTimKiem, 1);
    searchLayout->addWidget(btnTimKiem);
    mainLayout->addLayout(searchLayout);

    tableDanhBa = new QTableWidget();
    tableDanhBa->setColumnCount(6);
    tableDanhBa->setHorizontalHeaderLabels({"STT", "Loai", "Ten Chu / Doanh Nghiep", "CCCD / MST", "Dia Chi", "So Dien Thoai"});
    tableDanhBa->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableDanhBa->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    tableDanhBa->verticalHeader()->setVisible(false);
    tableDanhBa->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableDanhBa->setEditTriggers(QAbstractItemView::NoEditTriggers);
    mainLayout->addWidget(tableDanhBa);

    lblThongKe = new QLabel("Thong ke: Tong: 0 | Ca nhan: 0 | Doanh nghiep: 0");
    mainLayout->addWidget(lblThongKe);
    setCentralWidget(centralWidget);

    connect(btnDangXuat, &QPushButton::clicked, this, &DanhBaWindow::onDangXuat);
    connect(cbTinh, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &DanhBaWindow::onChonTinh);
    connect(btnTimKiem, &QPushButton::clicked, this, &DanhBaWindow::onTimKiem);
    connect(txtTimKiem, &QLineEdit::returnPressed, this, &DanhBaWindow::onTimKiem);
    connect(btnSapXep, &QPushButton::clicked, this, &DanhBaWindow::onSapXep);
    connect(btnThongKe, &QPushButton::clicked, this, &DanhBaWindow::onThongKe);
}

void DanhBaWindow::closeEvent(QCloseEvent *event)
{
    if (!isLoggingOut) QApplication::quit();
    QMainWindow::closeEvent(event);
}

void DanhBaWindow::onDangXuat()
{
    isLoggingOut = true;
    emit dangXuat();
    close();
}

void DanhBaWindow::taiDanhSachTinh(const string& tinhChon)
{
    cbTinh->blockSignals(true);
    cbTinh->clear();
    const auto& ds = QuanLyDanhBa::getInstance().getDanhSachThanhPho();
    int idxChon = 0;
    for (int i = 0; i < ds.size(); i++) {
        cbTinh->addItem(QString::fromStdString(ds[i]->getTenTinh()));
        if (!tinhChon.empty() && ds[i]->getTenTinh() == tinhChon) idxChon = i;
    }
    if (cbTinh->count() > 0) cbTinh->setCurrentIndex(idxChon);
    cbTinh->blockSignals(false);

    if (cbTinh->count() > 0) hienThiLenBang(cbTinh->currentText().toStdString());
    else {
        tableDanhBa->setRowCount(0);
        lblThongKe->setText("Thong ke: Tong: 0 | Ca nhan: 0 | Doanh nghiep: 0");
    }
}

void DanhBaWindow::hienThiLenBang(const string& tenTinh)
{
    ThanhPho* tp = QuanLyDanhBa::getInstance().timThanhPho(tenTinh);
    if (!tp) {
        tableDanhBa->setRowCount(0);
        lblThongKe->setText("Thong ke: Tong: 0 | Ca nhan: 0 | Doanh nghiep: 0");
        return;
    }

    const auto& ds = tp->getDanhSachThueBao();
    const string& mv = tp->getMaVung();
    const QString mvPrefix = QString::fromStdString("(" + mv + ") ");
    const bool laAdmin = (currentUser && currentUser->coQuyenChinhSua());
    const bool cungTinhUser = (!laAdmin && currentUser && mv == currentUser->getMaVung());
    const string& userSoDuoi = currentUser ? currentUser->getSoDuoi() : mv;
    const QColor highlightColor(46, 139, 87, 90);

    tableDanhBa->setUpdatesEnabled(false);
    tableDanhBa->setRowCount(ds.size());
    for (int i = 0; i < ds.size(); i++) {
        const ThueBaoCoDinh* tb = ds[i];
        bool laCuaToi = (cungTinhUser && tb->getSoDuoi() == userSoDuoi);
        QString dd = QString::fromStdString((laAdmin || laCuaToi) ? tb->getDinhDanh() : cheMaDinhDanh(tb->getDinhDanh()));

        dienDongBang(tableDanhBa, i, {
            QString::number(i + 1),
            tb->getLoai() == 1 ? "Ca Nhan" : "Doanh Nghiep",
            QString::fromStdString(tb->getTenDonVi()),
            dd,
            QString::fromStdString(tb->getDiaChi()),
            mvPrefix + QString::fromStdString(tb->getSoDuoi())
        }, laCuaToi ? &highlightColor : nullptr);
    }
    tableDanhBa->setUpdatesEnabled(true);

    lblThongKe->setText(
        QString("<b>Thong ke [%1]:</b> Tong: <b>%2</b> thue bao | Ca nhan: <b>%3</b> | Doanh nghiep: <b>%4</b>")
            .arg(QString::fromStdString(tenTinh))
            .arg(tp->getTongThueBao()).arg(tp->getSoCaNhan()).arg(tp->getSoDoanhNghiep())
    );
}

void DanhBaWindow::onChonTinh(int index)
{
    if (index >= 0) hienThiLenBang(cbTinh->currentText().toStdString());
}

void DanhBaWindow::onTimKiem()
{
    QString tuKhoa = txtTimKiem->text().trimmed();
    ThanhPho* tp = getTinhHienTai();
    if (tuKhoa.isEmpty() || !tp) return;

    bool canVeLai = (tp->getTrangThaiSapXep() != 1);
    int idx = tp->timViTriTheoSDT(tuKhoa.toStdString());
    if (canVeLai) hienThiLenBang(tp->getTenTinh());

    if (idx != -1 && idx < tableDanhBa->rowCount()) {
        tableDanhBa->selectRow(idx);
        tableDanhBa->scrollToItem(tableDanhBa->item(idx, 0));
        QMessageBox::information(this, "Binary Search", "Tim thay thue bao tren bang!");
    } else {
        QMessageBox::information(this, "Ket qua", "Khong tim thay so dien thoai nay!");
    }
}

void DanhBaWindow::onSapXep()
{
    ThanhPho* tp = getTinhHienTai();
    if (!tp) return;

    bool ok;
    QString chon = QInputDialog::getItem(this, "Sap Xep", "Chon tieu chi:", {"1. Theo So dien thoai", "2. Theo Ten (A-Z)"}, 0, false, &ok);
    if (!ok) return;

    tp->sapXepDanhBa(chon.startsWith("1") ? 1 : 2);
    if (currentUser && currentUser->coQuyenChinhSua()) QuanLyDanhBa::getInstance().ghiFileDanhBa();
    hienThiLenBang(tp->getTenTinh());
}

void DanhBaWindow::onThongKe()
{
    const auto& dsTP = QuanLyDanhBa::getInstance().getDanhSachThanhPho();

    QDialog dlg(this);
    dlg.setWindowTitle("BAO CAO THONG KE THUE BAO TOAN QUOC");
    dlg.resize(650, 400);

    QVBoxLayout *layout = new QVBoxLayout(&dlg);
    QTableWidget *tbl = new QTableWidget(&dlg);
    tbl->setColumnCount(5);
    tbl->setHorizontalHeaderLabels({"Tinh / Thanh Pho", "Ma Vung", "Ca Nhan", "Doanh Nghiep", "Tong Cong"});
    tbl->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tbl->verticalHeader()->setVisible(false);
    tbl->setEditTriggers(QAbstractItemView::NoEditTriggers);

    tbl->setUpdatesEnabled(false);
    tbl->setRowCount(dsTP.size());
    int tongCN = 0, tongDN = 0, tongAll = 0;
    for (int i = 0; i < dsTP.size(); i++) {
        const ThanhPho* tp = dsTP[i];
        int cn = tp->getSoCaNhan(), dn = tp->getSoDoanhNghiep(), tong = tp->getTongThueBao();
        tongCN += cn; tongDN += dn; tongAll += tong;

        dienDongBang(tbl, i, {
            QString::fromStdString(tp->getTenTinh()),
            QString::fromStdString(tp->getMaVung()),
            QString::number(cn), QString::number(dn), QString::number(tong)
        });
    }
    tbl->setUpdatesEnabled(true);
    layout->addWidget(tbl);

    layout->addWidget(new QLabel(
        QString("<b>TONG HOP:</b> %1 Tinh/TP | <b>%2</b> Thue bao (Ca nhan: <b>%3</b> - Doanh nghiep: <b>%4</b>)")
            .arg(dsTP.size()).arg(tongAll).arg(tongCN).arg(tongDN)
    ));

    QPushButton *btnDong = new QPushButton("Dong");
    connect(btnDong, &QPushButton::clicked, &dlg, &QDialog::accept);
    layout->addWidget(btnDong);
    dlg.exec();
}

// ==================== ADMINWINDOW (LOP CON) ====================
AdminWindow::AdminWindow(NguoiDung* user, QWidget *parent) : DanhBaWindow(user, parent) { khoiTao(); }

void AdminWindow::thietLapChucNangRieng()
{
    setWindowTitle("QUAN TRI DANH BA DIEN THOAI - ADMIN (PBL2)");
    tableDanhBa->setSelectionMode(QAbstractItemView::ExtendedSelection);

    QPushButton *btnThemTinh = new QPushButton("Them Tinh Moi");
    QPushButton *btnXoaTinh  = new QPushButton("Xoa Tinh Nay");
    topLayout->addWidget(btnThemTinh);
    topLayout->addWidget(btnXoaTinh);

    QGroupBox *grpForm = new QGroupBox("Thong Tin Thue Bao (Click dong tren bang de sua, giu Ctrl/Shift de chon xoa nhieu)");
    QGridLayout *formGrid = new QGridLayout(grpForm);

    cbLoai = new QComboBox();
    cbLoai->addItems({"Ca Nhan", "Doanh Nghiep"});
    txtTen      = taoInput("Ten chu ho / Doanh nghiep");
    lblDinhDanh = new QLabel("So CCCD:");
    txtDinhDanh = taoInput("Nhap so CCCD");
    txtDiaChi   = taoInput("Nhap dia chi");
    txtSoDuoi   = taoInput("Nhap so duoi dien thoai");

    formGrid->addWidget(new QLabel("Loai:"), 0, 0);    formGrid->addWidget(cbLoai, 0, 1);
    formGrid->addWidget(lblDinhDanh, 0, 2);            formGrid->addWidget(txtDinhDanh, 0, 3);
    formGrid->addWidget(new QLabel("So duoi:"), 0, 4); formGrid->addWidget(txtSoDuoi, 0, 5);
    formGrid->addWidget(new QLabel("Ten:"), 1, 0);     formGrid->addWidget(txtTen, 1, 1);
    formGrid->addWidget(new QLabel("Dia chi:"), 1, 2); formGrid->addWidget(txtDiaChi, 1, 3, 1, 3);
    mainLayout->addWidget(grpForm);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    QPushButton *btnThem = new QPushButton("Them Thue Bao");
    QPushButton *btnSua  = new QPushButton("Cap Nhat (Sua)");
    QPushButton *btnXoa  = new QPushButton("Xoa Da Chon");
    QPushButton *btnLoc  = new QPushButton("Loc Xoa Trung");
    btnLayout->addWidget(btnThem); btnLayout->addWidget(btnSua);
    btnLayout->addWidget(btnXoa);  btnLayout->addWidget(btnLoc);
    mainLayout->addLayout(btnLayout);

    connect(btnThemTinh, &QPushButton::clicked, this, &AdminWindow::onThemTinh);
    connect(btnXoaTinh,  &QPushButton::clicked, this, &AdminWindow::onXoaTinh);
    connect(btnThem,     &QPushButton::clicked, this, &AdminWindow::onThemThueBao);
    connect(btnSua,      &QPushButton::clicked, this, &AdminWindow::onSuaThueBao);
    connect(btnXoa,      &QPushButton::clicked, this, &AdminWindow::onXoaThueBao);
    connect(btnLoc,      &QPushButton::clicked, this, &AdminWindow::onXoaTrung);
    connect(tableDanhBa, &QTableWidget::cellClicked, this, &AdminWindow::onChonDong);
    connect(cbTinh, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &AdminWindow::lamMoiForm);
    connect(cbLoai, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int idx) {
        capNhatNhanDinhDanh(idx, lblDinhDanh, txtDinhDanh);
    });
}

void AdminWindow::onChonDong(int row, int)
{
    ThanhPho* tp = getTinhHienTai();
    if (!tp || row < 0 || row >= tp->getTongThueBao()) return;

    const ThueBaoCoDinh* tb = tp->getDanhSachThueBao()[row];
    cbLoai->setCurrentIndex(tb->getLoai() == 1 ? 0 : 1);
    txtTen->setText(QString::fromStdString(tb->getTenDonVi()));
    txtDinhDanh->setText(QString::fromStdString(tb->getDinhDanh()));
    txtDiaChi->setText(QString::fromStdString(tb->getDiaChi()));
    txtSoDuoi->setText(QString::fromStdString(tb->getSoDuoi()));
}

void AdminWindow::lamMoiForm()
{
    tableDanhBa->clearSelection();
    cbLoai->setCurrentIndex(0);
    txtTen->clear(); txtDinhDanh->clear(); txtDiaChi->clear(); txtSoDuoi->clear();
}

bool AdminWindow::layThongTinForm(string& ten, string& dd, string& dc, string& sd, const QString& thongBaoThieu)
{
    QString qTen = txtTen->text().trimmed(), qDd = txtDinhDanh->text().trimmed();
    QString qDc  = txtDiaChi->text().trimmed(), qSd = txtSoDuoi->text().trimmed();
    if (!kiemTraHopLe({qTen, qDd, qDc, qSd}, thongBaoThieu)) return false;
    if (!chiChuaChuSo(qSd)) {
        QMessageBox::warning(this, "Khong hop le", "So duoi dien thoai chi duoc chua cac chu so!");
        return false;
    }
    ten = qTen.toStdString(); dd = qDd.toStdString(); dc = qDc.toStdString(); sd = qSd.toStdString();
    return true;
}

void AdminWindow::onThemTinh()
{
    bool ok;
    QString ten = QInputDialog::getText(this, "Them Tinh", "Nhap ten tinh/thanh pho moi:", QLineEdit::Normal, "", &ok).trimmed();
    if (!ok || ten.isEmpty()) return;
    QString maVung = QInputDialog::getText(this, "Them Tinh", "Nhap ma vung (VD: 0236):", QLineEdit::Normal, "", &ok).trimmed();
    if (!ok || maVung.isEmpty() || !kiemTraHopLe({ten, maVung}, "")) return;
    if (!chiChuaChuSo(maVung)) {
        QMessageBox::warning(this, "Khong hop le", "Ma vung chi duoc chua cac chu so!");
        return;
    }

    string tenStr = ten.toStdString();
    if (!QuanLyDanhBa::getInstance().themTinh(tenStr, maVung.toStdString())) {
        QMessageBox::critical(this, "Loi", "Ten tinh hoac ma vung da ton tai!");
        return;
    }
    taiDanhSachTinh(tenStr);
}

void AdminWindow::onXoaTinh()
{
    ThanhPho* tp = getTinhHienTai();
    if (!tp) return;

    QString tinh = QString::fromStdString(tp->getTenTinh());
    if (QMessageBox::question(this, "Xac nhan", "Xoa tinh " + tinh + " va toan bo danh ba?", QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        string maVung = tp->getMaVung();
        QuanLyDanhBa::getInstance().xoaTinh(tp->getTenTinh());
        if (!maVung.empty()) QuanLyTaiKhoan::getInstance().huyLienKetTheoMaVung(maVung);
        taiDanhSachTinh();
        lamMoiForm();
    }
}

void AdminWindow::onThemThueBao()
{
    ThanhPho* tp = getTinhHienTai();
    string ten, dd, dc, sd;
    if (!tp || !layThongTinForm(ten, dd, dc, sd, "Vui long nhap day du thong tin o khung ben duoi!")) return;

    ThueBaoCoDinh* tb = (cbLoai->currentIndex() == 0)
        ? static_cast<ThueBaoCoDinh*>(new ThueBaoCaNhan(ten, dd, dc, sd))
        : static_cast<ThueBaoCoDinh*>(new ThueBaoDoanhNghiep(ten, dd, dc, sd));

    if (!tp->themThueBao(tb)) {
        delete tb;
        QMessageBox::critical(this, "Loi", "So dien thoai da ton tai trong tinh!");
        return;
    }

    QuanLyDanhBa::getInstance().ghiFileDanhBa();
    string tkMoi = QuanLyTaiKhoan::getInstance().taoTaiKhoanMacDinh(tp->getMaVung(), sd, ten);
    hienThiLenBang(tp->getTenTinh());
    lamMoiForm();

    QString thongBao = "Da them thue bao moi thanh cong!";
    if (!tkMoi.empty()) {
        thongBao += "\nTai khoan lien ket: " + QString::fromStdString(tkMoi) + " | Mat khau: 123456";
    }
    QMessageBox::information(this, "Thanh cong", thongBao);
}

void AdminWindow::onSuaThueBao()
{
    QModelIndexList selectedRows = tableDanhBa->selectionModel()->selectedRows();
    if (selectedRows.size() != 1) {
        QMessageBox::warning(this, "Chu y", selectedRows.isEmpty()
            ? "Vui long click chon mot thue bao tren bang de sua!"
            : "Chi duoc chon 1 thue bao khi sua!");
        return;
    }

    ThanhPho* tp = getTinhHienTai();
    int row = selectedRows.first().row();
    string ten, dd, dc, sd;
    if (!tp || row < 0 || row >= tp->getTongThueBao()) return;
    if (!layThongTinForm(ten, dd, dc, sd, "Vui long nhap day du thong tin can cap nhat!")) return;

    string soDuoiCu = tp->getDanhSachThueBao()[row]->getSoDuoi();
    if (!tp->suaThueBao(row, cbLoai->currentIndex() == 0 ? 1 : 2, ten, dd, dc, sd)) {
        QMessageBox::critical(this, "Loi", "So dien thoai moi bi trung lap!");
        return;
    }

    if (sd != soDuoiCu) QuanLyTaiKhoan::getInstance().capNhatSoDuoiLienKet(tp->getMaVung(), soDuoiCu, sd);
    QuanLyDanhBa::getInstance().ghiFileDanhBa();
    hienThiLenBang(tp->getTenTinh());
    lamMoiForm();
    QMessageBox::information(this, "Thanh cong", "Da cap nhat thong tin thue bao!");
}

void AdminWindow::onXoaThueBao()
{
    QModelIndexList selectedRows = tableDanhBa->selectionModel()->selectedRows();
    if (selectedRows.isEmpty()) {
        QMessageBox::warning(this, "Chu y", "Vui long chon it nhat 1 thue bao can xoa!\n(Giu Ctrl hoac Shift de chon nhieu dong)");
        return;
    }

    ThanhPho* tp = getTinhHienTai();
    if (!tp) return;

    QString cauHoi = (selectedRows.size() == 1)
        ? "Xoa thue bao " + tableDanhBa->item(selectedRows.first().row(), 2)->text() + "?"
        : "Ban co chac muon xoa " + QString::number(selectedRows.size()) + " thue bao da chon?";
    if (QMessageBox::question(this, "Xac nhan", cauHoi, QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes) return;

    const auto& ds = tp->getDanhSachThueBao();
    Vector<int> dsChiSo(selectedRows.size());
    Vector<string> dsSoCanXoa(selectedRows.size());
    for (int i = 0; i < selectedRows.size(); i++) {
        int r = selectedRows[i].row();
        if (r >= 0 && r < ds.size()) {
            dsChiSo.push_back(r);
            dsSoCanXoa.push_back(ds[r]->getSoDuoi());
        }
    }

    int soDaXoa = tp->xoaTheoChiSo(dsChiSo);
    if (soDaXoa > 0) {
        QuanLyTaiKhoan::getInstance().huyLienKetNhieuThueBao(tp->getMaVung(), dsSoCanXoa);
        QuanLyDanhBa::getInstance().ghiFileDanhBa();
        hienThiLenBang(tp->getTenTinh());
        lamMoiForm();
        QMessageBox::information(this, "Thanh cong", "Da xoa thanh cong " + QString::number(soDaXoa) + " thue bao!");
    }
}

void AdminWindow::onXoaTrung()
{
    ThanhPho* tp = getTinhHienTai();
    if (!tp) return;

    Vector<string> dsDaXoa = tp->xoaSoTrung();
    if (!dsDaXoa.empty()) QuanLyDanhBa::getInstance().ghiFileDanhBa();
    hienThiLenBang(tp->getTenTinh());
    lamMoiForm();

    if (dsDaXoa.empty()) {
        QMessageBox::information(this, "Loc trung", "Khong co so nao bi trung!");
        return;
    }
    QString msg = "Da xoa " + QString::number(dsDaXoa.size()) + " so dien thoai bi trung:\n";
    for (int i = 0; i < dsDaXoa.size(); i++) msg += "- " + QString::fromStdString(dsDaXoa[i]) + "\n";
    QMessageBox::information(this, "Loc trung", msg);
}

// ==================== USERWINDOW (LOP CON) ====================
UserWindow::UserWindow(NguoiDung* user, QWidget *parent) : DanhBaWindow(user, parent)
{
    khoiTao();
    taiThongTinThueBaoCuaToi(true);
}

void UserWindow::thietLapChucNangRieng()
{
    setWindowTitle("TRA CUU & QUAN LY THUE BAO CA NHAN - USER (PBL2)");

    QGroupBox *grpCuaToi = new QGroupBox("Thong Tin Thue Bao Cua Toi (Ban chi duoc chinh sua thong tin cua chinh minh)");
    QGridLayout *grid = new QGridLayout(grpCuaToi);

    lblThongTinSoHuu = new QLabel("Dang tai thong tin thue bao...");
    cbLoaiCuaToi = new QComboBox();
    cbLoaiCuaToi->addItems({"Ca Nhan", "Doanh Nghiep"});
    lblDinhDanhCuaToi = new QLabel("So CCCD:");
    txtDinhDanhCuaToi = taoInput("Nhap so CCCD");
    txtTenCuaToi      = taoInput("Nhap ten chu thue bao / Doanh nghiep");
    txtDiaChiCuaToi   = taoInput("Nhap dia chi");
    btnCapNhatCuaToi  = new QPushButton("Cap Nhat Thong Tin");

    grid->addWidget(lblThongTinSoHuu, 0, 0, 1, 5);
    grid->addWidget(new QLabel("Loai:"), 1, 0);    grid->addWidget(cbLoaiCuaToi, 1, 1);
    grid->addWidget(lblDinhDanhCuaToi, 1, 2);      grid->addWidget(txtDinhDanhCuaToi, 1, 3, 1, 2);
    grid->addWidget(new QLabel("Ten:"), 2, 0);     grid->addWidget(txtTenCuaToi, 2, 1);
    grid->addWidget(new QLabel("Dia chi:"), 2, 2); grid->addWidget(txtDiaChiCuaToi, 2, 3);
    grid->addWidget(btnCapNhatCuaToi, 2, 4);
    mainLayout->addWidget(grpCuaToi);

    connect(btnCapNhatCuaToi, &QPushButton::clicked, this, &UserWindow::onCapNhatCuaToi);
    connect(cbLoaiCuaToi, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int idx) {
        capNhatNhanDinhDanh(idx, lblDinhDanhCuaToi, txtDinhDanhCuaToi);
    });
}

void UserWindow::taiThongTinThueBaoCuaToi(bool chonTinh)
{
    auto khoaForm = [this](const QString& thongBao) {
        lblThongTinSoHuu->setText(thongBao);
        QWidget* ds[] = {cbLoaiCuaToi, txtDinhDanhCuaToi, txtTenCuaToi, txtDiaChiCuaToi, btnCapNhatCuaToi};
        for (QWidget* w : ds) w->setEnabled(false);
    };

    if (!currentUser || currentUser->getMaVung().empty() || currentUser->getSoDuoi().empty()) {
        khoaForm("<i>Tai khoan nay chua duoc lien ket voi thue bao nao.</i>");
        return;
    }

    ThanhPho* tp = QuanLyDanhBa::getInstance().timThanhPhoTheoMaVung(currentUser->getMaVung());
    if (!tp) { khoaForm("<i>Khong tim thay du lieu tinh/thanh pho cua thue bao.</i>"); return; }

    int idx = tp->timViTriKhongSapXep(currentUser->getSoDuoi());
    if (idx == -1) { khoaForm("<i>Thue bao lien ket khong con ton tai trong he thong.</i>"); return; }

    const ThueBaoCoDinh* tb = tp->getDanhSachThueBao()[idx];
    bool chuaDu = tb->getTenDonVi().empty() || tb->getDinhDanh().empty() || tb->getDiaChi().empty();

    lblThongTinSoHuu->setText(
        QString("<b>Tinh/TP:</b> %1 | <b>So dien thoai:</b> (%2) %3%4")
            .arg(QString::fromStdString(tp->getTenTinh()))
            .arg(QString::fromStdString(tp->getMaVung()))
            .arg(QString::fromStdString(tb->getSoDuoi()))
            .arg(chuaDu ? " <span style='color:#d9534f;'>(Chua cap nhat day du thong tin!)</span>" : "")
    );

    cbLoaiCuaToi->setCurrentIndex(tb->getLoai() == 1 ? 0 : 1);
    txtTenCuaToi->setText(QString::fromStdString(tb->getTenDonVi()));
    txtDinhDanhCuaToi->setText(QString::fromStdString(tb->getDinhDanh()));
    txtDiaChiCuaToi->setText(QString::fromStdString(tb->getDiaChi()));
    if (chonTinh) cbTinh->setCurrentText(QString::fromStdString(tp->getTenTinh()));
}

void UserWindow::onCapNhatCuaToi()
{
    if (!currentUser) return;
    QString ten = txtTenCuaToi->text().trimmed(), dd = txtDinhDanhCuaToi->text().trimmed(), dc = txtDiaChiCuaToi->text().trimmed();
    if (!kiemTraHopLe({ten, dd, dc}, "Vui long nhap day du Ten, CCCD/MST va Dia chi!")) return;

    ThanhPho* tp = QuanLyDanhBa::getInstance().timThanhPhoTheoMaVung(currentUser->getMaVung());
    int idx = tp ? tp->timViTriKhongSapXep(currentUser->getSoDuoi()) : -1;
    if (idx == -1) return;

    tp->suaThueBao(idx, cbLoaiCuaToi->currentIndex() == 0 ? 1 : 2, ten.toStdString(), dd.toStdString(), dc.toStdString(), currentUser->getSoDuoi());
    QuanLyDanhBa::getInstance().ghiFileDanhBa();
    taiThongTinThueBaoCuaToi(false);
    hienThiLenBang(cbTinh->currentText().toStdString());
    QMessageBox::information(this, "Thanh cong", "Da cap nhat thong tin thue bao cua ban!");
}