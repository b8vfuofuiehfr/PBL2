#include "DanhBaWindow.h"

static string cheMaDinhDanh(const string& dd)
{
    if (dd.empty()) return "";
    if (dd.length() <= 6) return "******";
    return dd.substr(0, 3) + "****" + dd.substr(dd.length() - 3);
}

// ==================== DANHBAWINDOW (LOP CHA) ====================
DanhBaWindow::DanhBaWindow(NguoiDung* user, QWidget *parent)
    : QMainWindow(parent), currentUser(user), isLoggingOut(false) {}

DanhBaWindow::~DanhBaWindow()
{
    delete currentUser;
}

void DanhBaWindow::khoiTao()
{
    thietLapGiaoDienChung();
    thietLapChucNangRieng();
    taiDanhSachTinh();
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
    if (index == 0) {
        lbl->setText("So CCCD:");
        txt->setPlaceholderText("Nhap so CCCD");
    } else {
        lbl->setText("Ma so thue:");
        txt->setPlaceholderText("Nhap ma so thue");
    }
}

void DanhBaWindow::thietLapGiaoDienChung()
{
    resize(980, 680);

    QWidget *centralWidget = new QWidget(this);
    mainLayout = new QVBoxLayout(centralWidget);

    QHBoxLayout *authLayout = new QHBoxLayout();
    QString ten = currentUser ? QString::fromStdString(currentUser->getTenDangNhap()) : "User";
    QString role = currentUser ? QString::fromStdString(currentUser->getVaiTro()) : "USER";
    lblVaiTro = new QLabel("Nguoi dung: <b>" + ten + "</b> | Vai tro: <b>" + role + "</b>");
    btnDangXuat = new QPushButton("Dang Xuat / Doi Tai Khoan");
    authLayout->addWidget(lblVaiTro, 1);
    authLayout->addWidget(btnDangXuat);
    mainLayout->addLayout(authLayout);

    topLayout = new QHBoxLayout();
    cbTinh = new QComboBox();
    btnSapXep = new QPushButton("Sap Xep");
    btnThongKe = new QPushButton("Thong Ke");
    topLayout->addWidget(new QLabel("Tinh/TP:"));
    topLayout->addWidget(cbTinh, 1);
    topLayout->addWidget(btnSapXep);
    topLayout->addWidget(btnThongKe);
    mainLayout->addLayout(topLayout);

    QHBoxLayout *searchLayout = new QHBoxLayout();
    txtTimKiem = new QLineEdit();
    txtTimKiem->setPlaceholderText("Nhap so duoi can tim");
    btnTimKiem = new QPushButton("Tim Kiem");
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

void DanhBaWindow::taiDanhSachTinh()
{
    cbTinh->blockSignals(true);
    cbTinh->clear();
    const auto& ds = QuanLyDanhBa::getInstance().getDanhSachThanhPho();
    for (int i = 0; i < ds.size(); i++) {
        cbTinh->addItem(QString::fromStdString(ds[i]->getTenTinh()));
    }
    cbTinh->blockSignals(false);

    if (cbTinh->count() > 0) hienThiLenBang(cbTinh->currentText().toStdString());
    else {
        tableDanhBa->setRowCount(0);
        lblThongKe->setText("Thong ke: Tong: 0 | Ca nhan: 0 | Doanh nghiep: 0");
    }
}

void DanhBaWindow::hienThiLenBang(const string& tenTinh)
{
    tableDanhBa->setRowCount(0);
    ThanhPho* tp = QuanLyDanhBa::getInstance().timThanhPho(tenTinh);
    if (tp == nullptr) {
        lblThongKe->setText("Thong ke: Tong: 0 | Ca nhan: 0 | Doanh nghiep: 0");
        return;
    }

    auto& ds = tp->getDanhSachThueBao();
    string mv = tp->getMaVung();
    bool laAdmin = (currentUser != nullptr && currentUser->coQuyenChinhSua());

    for (int i = 0; i < ds.size(); i++) {
        bool laCuaToi = (!laAdmin && currentUser != nullptr
                         && mv == currentUser->getMaVung()
                         && ds[i]->getSoDuoi() == currentUser->getSoDuoi());

        string dinhDanh = (laAdmin || laCuaToi) ? ds[i]->getDinhDanh() : cheMaDinhDanh(ds[i]->getDinhDanh());

        tableDanhBa->insertRow(i);
        tableDanhBa->setItem(i, 0, new QTableWidgetItem(QString::number(i + 1)));
        tableDanhBa->setItem(i, 1, new QTableWidgetItem(ds[i]->getLoai() == 1 ? "Ca Nhan" : "Doanh Nghiep"));
        tableDanhBa->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(ds[i]->getTenDonVi())));
        tableDanhBa->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(dinhDanh)));
        tableDanhBa->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(ds[i]->getDiaChi())));
        tableDanhBa->setItem(i, 5, new QTableWidgetItem(QString::fromStdString("(" + mv + ") " + ds[i]->getSoDuoi())));

        if (laCuaToi) {
            for (int col = 0; col < 6; col++) {
                tableDanhBa->item(i, col)->setBackground(QColor(46, 139, 87, 90));
            }
        }
    }

    lblThongKe->setText(
        QString("<b>Thong ke [%1]:</b> Tong: <b>%2</b> thue bao | Ca nhan: <b>%3</b> | Doanh nghiep: <b>%4</b>")
            .arg(QString::fromStdString(tenTinh))
            .arg(tp->getTongThueBao())
            .arg(tp->getSoCaNhan())
            .arg(tp->getSoDoanhNghiep())
    );
}

void DanhBaWindow::onChonTinh(int index)
{
    if (index >= 0) hienThiLenBang(cbTinh->currentText().toStdString());
}

void DanhBaWindow::onTimKiem()
{
    QString tuKhoa = txtTimKiem->text().trimmed();
    if (tuKhoa.isEmpty()) return;

    string tinh = cbTinh->currentText().toStdString();
    ThanhPho* tp = QuanLyDanhBa::getInstance().timThanhPho(tinh);
    if (tp == nullptr) return;

    bool timThay = tp->kiemTraTonTai(tuKhoa.toStdString());
    hienThiLenBang(tinh);

    if (timThay) {
        for (int i = 0; i < tableDanhBa->rowCount(); i++) {
            if (tableDanhBa->item(i, 5)->text().endsWith(" " + tuKhoa)) {
                tableDanhBa->selectRow(i);
                QMessageBox::information(this, "Binary Search", "Tim thay thue bao tren bang!");
                return;
            }
        }
    } else {
        QMessageBox::information(this, "Ket qua", "Khong tim thay so dien thoai nay!");
    }
}

void DanhBaWindow::onSapXep()
{
    if (cbTinh->count() == 0) return;
    string tinh = cbTinh->currentText().toStdString();
    ThanhPho* tp = QuanLyDanhBa::getInstance().timThanhPho(tinh);
    if (tp == nullptr) return;

    bool ok;
    QString chon = QInputDialog::getItem(this, "Sap Xep", "Chon tieu chi:", {"1. Theo So dien thoai", "2. Theo Ten (A-Z)"}, 0, false, &ok);
    if (!ok) return;

    tp->sapXepDanhBa(chon.startsWith("1") ? 1 : 2);
    if (currentUser != nullptr && currentUser->coQuyenChinhSua()) {
        QuanLyDanhBa::getInstance().ghiFile();
    }
    hienThiLenBang(tinh);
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

    int tongCN = 0, tongDN = 0, tongAll = 0;
    for (int i = 0; i < dsTP.size(); i++) {
        ThanhPho* tp = dsTP[i];
        int cn = tp->getSoCaNhan(), dn = tp->getSoDoanhNghiep(), tong = tp->getTongThueBao();
        tongCN += cn; tongDN += dn; tongAll += tong;

        tbl->insertRow(i);
        tbl->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(tp->getTenTinh())));
        tbl->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(tp->getMaVung())));
        tbl->setItem(i, 2, new QTableWidgetItem(QString::number(cn)));
        tbl->setItem(i, 3, new QTableWidgetItem(QString::number(dn)));
        tbl->setItem(i, 4, new QTableWidgetItem(QString::number(tong)));
    }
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
AdminWindow::AdminWindow(NguoiDung* user, QWidget *parent)
    : DanhBaWindow(user, parent)
{
    khoiTao();
}

void AdminWindow::thietLapChucNangRieng()
{
    setWindowTitle("QUAN TRI DANH BA DIEN THOAI - ADMIN (PBL2)");
    tableDanhBa->setSelectionMode(QAbstractItemView::ExtendedSelection);

    btnThemTinh = new QPushButton("Them Tinh Moi");
    btnXoaTinh  = new QPushButton("Xoa Tinh Nay");
    topLayout->addWidget(btnThemTinh);
    topLayout->addWidget(btnXoaTinh);

    QGroupBox *grpForm = new QGroupBox("Thong Tin Thue Bao (Click dong tren bang de sua, giu Ctrl/Shift de chon xoa nhieu)");
    QGridLayout *formGrid = new QGridLayout(grpForm);

    cbLoai = new QComboBox();
    cbLoai->addItems({"Ca Nhan", "Doanh Nghiep"});

    txtTen = new QLineEdit();
    txtTen->setPlaceholderText("Ten chu ho / Doanh nghiep");

    lblDinhDanh = new QLabel("So CCCD:");
    txtDinhDanh = new QLineEdit();
    txtDinhDanh->setPlaceholderText("Nhap so CCCD");

    txtDiaChi = new QLineEdit();
    txtDiaChi->setPlaceholderText("Nhap dia chi");

    txtSoDuoi = new QLineEdit();
    txtSoDuoi->setPlaceholderText("Nhap so duoi dien thoai");

    formGrid->addWidget(new QLabel("Loai:"), 0, 0);
    formGrid->addWidget(cbLoai, 0, 1);
    formGrid->addWidget(lblDinhDanh, 0, 2);
    formGrid->addWidget(txtDinhDanh, 0, 3);
    formGrid->addWidget(new QLabel("So duoi:"), 0, 4);
    formGrid->addWidget(txtSoDuoi, 0, 5);

    formGrid->addWidget(new QLabel("Ten:"), 1, 0);
    formGrid->addWidget(txtTen, 1, 1);
    formGrid->addWidget(new QLabel("Dia chi:"), 1, 2);
    formGrid->addWidget(txtDiaChi, 1, 3, 1, 3);
    mainLayout->addWidget(grpForm);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnThemThueBao = new QPushButton("Them Thue Bao");
    btnSuaThueBao  = new QPushButton("Cap Nhat (Sua)");
    btnXoaThueBao  = new QPushButton("Xoa Da Chon");
    btnXoaTrung    = new QPushButton("Loc Xoa Trung");

    btnLayout->addWidget(btnThemThueBao);
    btnLayout->addWidget(btnSuaThueBao);
    btnLayout->addWidget(btnXoaThueBao);
    btnLayout->addWidget(btnXoaTrung);
    mainLayout->addLayout(btnLayout);

    connect(btnThemTinh, &QPushButton::clicked, this, &AdminWindow::onThemTinh);
    connect(btnXoaTinh, &QPushButton::clicked, this, &AdminWindow::onXoaTinh);
    connect(btnThemThueBao, &QPushButton::clicked, this, &AdminWindow::onThemThueBao);
    connect(btnSuaThueBao, &QPushButton::clicked, this, &AdminWindow::onSuaThueBao);
    connect(btnXoaThueBao, &QPushButton::clicked, this, &AdminWindow::onXoaThueBao);
    connect(btnXoaTrung, &QPushButton::clicked, this, &AdminWindow::onXoaTrung);
    connect(tableDanhBa, &QTableWidget::cellClicked, this, &AdminWindow::onChonDong);
    connect(cbTinh, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &AdminWindow::lamMoiForm);
    connect(cbLoai, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int idx) {
        capNhatNhanDinhDanh(idx, lblDinhDanh, txtDinhDanh);
    });
}

void AdminWindow::onChonDong(int row, int)
{
    ThanhPho* tp = QuanLyDanhBa::getInstance().timThanhPho(cbTinh->currentText().toStdString());
    if (tp == nullptr) return;

    auto& ds = tp->getDanhSachThueBao();
    if (row < 0 || row >= ds.size()) return;

    cbLoai->setCurrentIndex(ds[row]->getLoai() == 1 ? 0 : 1);
    txtTen->setText(QString::fromStdString(ds[row]->getTenDonVi()));
    txtDinhDanh->setText(QString::fromStdString(ds[row]->getDinhDanh()));
    txtDiaChi->setText(QString::fromStdString(ds[row]->getDiaChi()));
    txtSoDuoi->setText(QString::fromStdString(ds[row]->getSoDuoi()));
}

void AdminWindow::lamMoiForm()
{
    tableDanhBa->clearSelection();
    cbLoai->setCurrentIndex(0);
    txtTen->clear();
    txtDinhDanh->clear();
    txtDiaChi->clear();
    txtSoDuoi->clear();
}

void AdminWindow::onThemTinh()
{
    bool ok;
    QString ten = QInputDialog::getText(this, "Them Tinh", "Nhap ten tinh/thanh pho moi:", QLineEdit::Normal, "", &ok).trimmed();
    if (!ok || ten.isEmpty()) return;

    QString maVung = QInputDialog::getText(this, "Them Tinh", "Nhap ma vung (VD: 0236):", QLineEdit::Normal, "", &ok).trimmed();
    if (!ok || maVung.isEmpty()) return;

    if (!kiemTraHopLe({ten, maVung}, "")) return;

    if (!QuanLyDanhBa::getInstance().themTinh(ten.toStdString(), maVung.toStdString())) {
        QMessageBox::critical(this, "Loi", "Ten tinh hoac ma vung da ton tai!");
        return;
    }

    taiDanhSachTinh();
    cbTinh->setCurrentText(ten);
}

void AdminWindow::onXoaTinh()
{
    if (cbTinh->count() == 0) return;
    QString tinh = cbTinh->currentText();
    if (QMessageBox::question(this, "Xac nhan", "Xoa tinh " + tinh + " va toan bo danh ba?", QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        ThanhPho* tp = QuanLyDanhBa::getInstance().timThanhPho(tinh.toStdString());
        string maVung = tp ? tp->getMaVung() : "";

        QuanLyDanhBa::getInstance().xoaTinh(tinh.toStdString());
        if (!maVung.empty()) QuanLyTaiKhoan::getInstance().huyLienKetTheoMaVung(maVung);

        taiDanhSachTinh();
        lamMoiForm();
    }
}

void AdminWindow::onThemThueBao()
{
    if (cbTinh->count() == 0) return;
    string tinh = cbTinh->currentText().toStdString();
    ThanhPho* tp = QuanLyDanhBa::getInstance().timThanhPho(tinh);
    if (tp == nullptr) return;

    QString ten = txtTen->text().trimmed();
    QString dd  = txtDinhDanh->text().trimmed();
    QString dc  = txtDiaChi->text().trimmed();
    QString sd  = txtSoDuoi->text().trimmed();

    if (!kiemTraHopLe({ten, dd, dc, sd}, "Vui long nhap day du thong tin o khung ben duoi!")) return;

    ThueBaoCoDinh* tb = (cbLoai->currentIndex() == 0)
        ? static_cast<ThueBaoCoDinh*>(new ThueBaoCaNhan(ten.toStdString(), dd.toStdString(), dc.toStdString(), sd.toStdString()))
        : static_cast<ThueBaoCoDinh*>(new ThueBaoDoanhNghiep(ten.toStdString(), dd.toStdString(), dc.toStdString(), sd.toStdString()));

    if (!tp->themThueBao(tb)) {
        delete tb;
        hienThiLenBang(tinh);
        QMessageBox::critical(this, "Loi", "So dien thoai da ton tai trong tinh!");
        return;
    }

    QuanLyDanhBa::getInstance().ghiFile();
    hienThiLenBang(tinh);
    lamMoiForm();
    QMessageBox::information(this, "Thanh cong", "Da them thue bao moi thanh cong!");
}

void AdminWindow::onSuaThueBao()
{
    QModelIndexList selectedRows = tableDanhBa->selectionModel()->selectedRows();
    if (selectedRows.isEmpty()) {
        QMessageBox::warning(this, "Chu y", "Vui long click chon mot thue bao tren bang de sua!");
        return;
    }
    if (selectedRows.size() > 1) {
        QMessageBox::warning(this, "Chu y", "Chi duoc chon 1 thue bao khi sua!");
        return;
    }

    int row = selectedRows.first().row();
    string tinh = cbTinh->currentText().toStdString();
    ThanhPho* tp = QuanLyDanhBa::getInstance().timThanhPho(tinh);
    if (tp == nullptr) return;

    auto& ds = tp->getDanhSachThueBao();
    if (row < 0 || row >= ds.size()) return;
    string soDuoiCu = ds[row]->getSoDuoi();

    QString ten = txtTen->text().trimmed();
    QString dd  = txtDinhDanh->text().trimmed();
    QString dc  = txtDiaChi->text().trimmed();
    QString sd  = txtSoDuoi->text().trimmed();

    if (!kiemTraHopLe({ten, dd, dc, sd}, "Vui long nhap day du thong tin can cap nhat!")) return;

    int loai = (cbLoai->currentIndex() == 0) ? 1 : 2;
    if (!tp->suaThueBao(row, loai, ten.toStdString(), dd.toStdString(), dc.toStdString(), sd.toStdString())) {
        hienThiLenBang(tinh);
        QMessageBox::critical(this, "Loi", "So dien thoai moi bi trung lap!");
        return;
    }

    if (sd.toStdString() != soDuoiCu) {
        QuanLyTaiKhoan::getInstance().capNhatSoDuoiLienKet(tp->getMaVung(), soDuoiCu, sd.toStdString());
    }

    QuanLyDanhBa::getInstance().ghiFile();
    hienThiLenBang(tinh);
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

    string tinh = cbTinh->currentText().toStdString();
    ThanhPho* tp = QuanLyDanhBa::getInstance().timThanhPho(tinh);
    if (tp == nullptr) return;

    QString cauHoi = (selectedRows.size() == 1)
        ? "Xoa thue bao " + tableDanhBa->item(selectedRows.first().row(), 2)->text() + "?"
        : "Ban co chac muon xoa " + QString::number(selectedRows.size()) + " thue bao da chon?";

    if (QMessageBox::question(this, "Xac nhan", cauHoi, QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes) return;

    auto& ds = tp->getDanhSachThueBao();
    Vector<string> dsSoCanXoa;
    for (int i = 0; i < selectedRows.size(); i++) {
        int r = selectedRows[i].row();
        if (r >= 0 && r < ds.size()) dsSoCanXoa.push_back(ds[r]->getSoDuoi());
    }

    int soDaXoa = 0;
    for (int i = 0; i < dsSoCanXoa.size(); i++) {
        if (tp->xoaThueBao(dsSoCanXoa[i])) {
            QuanLyTaiKhoan::getInstance().huyLienKetThueBao(tp->getMaVung(), dsSoCanXoa[i]);
            soDaXoa++;
        }
    }

    if (soDaXoa > 0) {
        QuanLyDanhBa::getInstance().ghiFile();
        hienThiLenBang(tinh);
        lamMoiForm();
        QMessageBox::information(this, "Thanh cong", "Da xoa thanh cong " + QString::number(soDaXoa) + " thue bao!");
    }
}

void AdminWindow::onXoaTrung()
{
    if (cbTinh->count() == 0) return;
    string tinh = cbTinh->currentText().toStdString();
    ThanhPho* tp = QuanLyDanhBa::getInstance().timThanhPho(tinh);
    if (tp == nullptr) return;

    Vector<string> dsDaXoa = tp->xoaSoTrung();
    if (!dsDaXoa.empty()) QuanLyDanhBa::getInstance().ghiFile();
    hienThiLenBang(tinh);
    lamMoiForm();

    if (!dsDaXoa.empty()) {
        QString msg = "Da xoa " + QString::number(dsDaXoa.size()) + " so dien thoai bi trung:\n";
        for (int i = 0; i < dsDaXoa.size(); i++) msg += "- " + QString::fromStdString(dsDaXoa[i]) + "\n";
        QMessageBox::information(this, "Loc trung", msg);
    } else {
        QMessageBox::information(this, "Loc trung", "Khong co so nao bi trung!");
    }
}

// ==================== USERWINDOW (LOP CON) ====================
UserWindow::UserWindow(NguoiDung* user, QWidget *parent)
    : DanhBaWindow(user, parent)
{
    khoiTao();
    taiThongTinThueBaoCuaToi();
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
    txtDinhDanhCuaToi = new QLineEdit();
    txtDinhDanhCuaToi->setPlaceholderText("Nhap so CCCD");

    txtTenCuaToi = new QLineEdit();
    txtTenCuaToi->setPlaceholderText("Nhap ten chu thue bao / Doanh nghiep");

    txtDiaChiCuaToi = new QLineEdit();
    txtDiaChiCuaToi->setPlaceholderText("Nhap dia chi");

    btnCapNhatCuaToi = new QPushButton("Cap Nhat Thong Tin");

    grid->addWidget(lblThongTinSoHuu, 0, 0, 1, 5);
    grid->addWidget(new QLabel("Loai:"), 1, 0);
    grid->addWidget(cbLoaiCuaToi, 1, 1);
    grid->addWidget(lblDinhDanhCuaToi, 1, 2);
    grid->addWidget(txtDinhDanhCuaToi, 1, 3, 1, 2);

    grid->addWidget(new QLabel("Ten:"), 2, 0);
    grid->addWidget(txtTenCuaToi, 2, 1);
    grid->addWidget(new QLabel("Dia chi:"), 2, 2);
    grid->addWidget(txtDiaChiCuaToi, 2, 3);
    grid->addWidget(btnCapNhatCuaToi, 2, 4);
    mainLayout->addWidget(grpCuaToi);

    connect(btnCapNhatCuaToi, &QPushButton::clicked, this, &UserWindow::onCapNhatCuaToi);
    connect(cbLoaiCuaToi, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int idx) {
        capNhatNhanDinhDanh(idx, lblDinhDanhCuaToi, txtDinhDanhCuaToi);
    });
}

void UserWindow::taiThongTinThueBaoCuaToi()
{
    auto khoaForm = [this](const QString& thongBao) {
        lblThongTinSoHuu->setText(thongBao);
        cbLoaiCuaToi->setEnabled(false);
        txtDinhDanhCuaToi->setEnabled(false);
        txtTenCuaToi->setEnabled(false);
        txtDiaChiCuaToi->setEnabled(false);
        btnCapNhatCuaToi->setEnabled(false);
    };

    if (currentUser == nullptr || currentUser->getMaVung().empty() || currentUser->getSoDuoi().empty()) {
        khoaForm("<i>Tai khoan nay chua duoc lien ket voi thue bao nao.</i>");
        return;
    }

    ThanhPho* tp = QuanLyDanhBa::getInstance().timThanhPhoTheoMaVung(currentUser->getMaVung());
    if (tp == nullptr) {
        khoaForm("<i>Khong tim thay du lieu tinh/thanh pho cua thue bao.</i>");
        return;
    }

    ThueBaoCoDinh* tbCuaToi = nullptr;
    const auto& ds = tp->getDanhSachThueBao();
    for (int i = 0; i < ds.size(); i++) {
        if (ds[i]->getSoDuoi() == currentUser->getSoDuoi()) {
            tbCuaToi = ds[i];
            break;
        }
    }

    if (tbCuaToi == nullptr) {
        khoaForm("<i>Thue bao lien ket khong con ton tai trong he thong.</i>");
        return;
    }

    bool chuaCapNhat = tbCuaToi->getTenDonVi().empty() || tbCuaToi->getDinhDanh().empty() || tbCuaToi->getDiaChi().empty();
    QString canhBao = chuaCapNhat ? " <span style='color:#d9534f;'>(Chua cap nhat day du thong tin!)</span>" : "";

    lblThongTinSoHuu->setText(
        QString("<b>Tinh/TP:</b> %1 | <b>So dien thoai:</b> (%2) %3%4")
            .arg(QString::fromStdString(tp->getTenTinh()))
            .arg(QString::fromStdString(tp->getMaVung()))
            .arg(QString::fromStdString(tbCuaToi->getSoDuoi()))
            .arg(canhBao)
    );

    cbLoaiCuaToi->setCurrentIndex(tbCuaToi->getLoai() == 1 ? 0 : 1);
    txtTenCuaToi->setText(QString::fromStdString(tbCuaToi->getTenDonVi()));
    txtDinhDanhCuaToi->setText(QString::fromStdString(tbCuaToi->getDinhDanh()));
    txtDiaChiCuaToi->setText(QString::fromStdString(tbCuaToi->getDiaChi()));

    cbTinh->setCurrentText(QString::fromStdString(tp->getTenTinh()));
}

void UserWindow::onCapNhatCuaToi()
{
    if (currentUser == nullptr) return;

    QString tenMoi = txtTenCuaToi->text().trimmed();
    QString ddMoi  = txtDinhDanhCuaToi->text().trimmed();
    QString dcMoi  = txtDiaChiCuaToi->text().trimmed();

    if (!kiemTraHopLe({tenMoi, ddMoi, dcMoi}, "Vui long nhap day du Ten, CCCD/MST va Dia chi!")) return;

    ThanhPho* tp = QuanLyDanhBa::getInstance().timThanhPhoTheoMaVung(currentUser->getMaVung());
    if (tp == nullptr) return;

    int loaiMoi = (cbLoaiCuaToi->currentIndex() == 0) ? 1 : 2;
    const auto& ds = tp->getDanhSachThueBao();

    for (int i = 0; i < ds.size(); i++) {
        if (ds[i]->getSoDuoi() == currentUser->getSoDuoi()) {
            tp->suaThueBao(i, loaiMoi, tenMoi.toStdString(), ddMoi.toStdString(), dcMoi.toStdString(), currentUser->getSoDuoi());
            QuanLyDanhBa::getInstance().ghiFile();
            taiThongTinThueBaoCuaToi();
            hienThiLenBang(cbTinh->currentText().toStdString());
            QMessageBox::information(this, "Thanh cong", "Da cap nhat thong tin thue bao cua ban!");
            return;
        }
    }
}