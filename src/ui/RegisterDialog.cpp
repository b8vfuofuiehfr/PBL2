#include "RegisterDialog.h"

static ThanhPho* tachSDT(const string& sdt, string& soDuoiOut)
{
    if (sdt.empty()) return nullptr;
    for (char c : sdt) {
        if (c < '0' || c > '9') return nullptr;
    }

    const auto& dsTP = QuanLyDanhBa::getInstance().getDanhSachThanhPho();
    ThanhPho* bestTP = nullptr;
    size_t maxLen = 0;

    for (int i = 0; i < dsTP.size(); i++) {
        const string& mv = dsTP[i]->getMaVung();
        if (!mv.empty() && sdt.size() > mv.size() && sdt.compare(0, mv.size(), mv) == 0) 
            if (mv.size() > maxLen) {
                maxLen = mv.size();
                bestTP = dsTP[i];
            }
    }

    if (bestTP != nullptr) soDuoiOut = sdt.substr(maxLen);
    
    return bestTP;
}

RegisterDialog::RegisterDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle("DANG KY TAI KHOAN MOI");
    resize(420, 270);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QLabel *lblTitle = new QLabel("DANG KY TAI KHOAN NGUOI DUNG");
    lblTitle->setAlignment(Qt::AlignCenter);
    QFont f = lblTitle->font();
    f.setBold(true);
    lblTitle->setFont(f);
    mainLayout->addWidget(lblTitle);

    QFormLayout *form = new QFormLayout();
    txtUser = new QLineEdit();
    txtUser->setPlaceholderText("Nhap ten dang nhap");

    txtPass = new QLineEdit();
    txtPass->setPlaceholderText("Nhap mat khau");
    txtPass->setEchoMode(QLineEdit::Password);

    txtConfirmPass = new QLineEdit();
    txtConfirmPass->setPlaceholderText("Nhap lai mat khau");
    txtConfirmPass->setEchoMode(QLineEdit::Password);

    txtSDT = new QLineEdit();
    txtSDT->setPlaceholderText("VD: 02363881234 hoac 02839301234");

    lblTinhNhanDien = new QLabel("<i>Nhap SĐT kem ma vung de tu dong nhan dien Tinh/TP</i>");

    form->addRow("Tai khoan:", txtUser);
    form->addRow("Mat khau:", txtPass);
    form->addRow("Xac nhan:", txtConfirmPass);
    form->addRow("So dien thoai:", txtSDT);
    form->addRow("Nhan dien:", lblTinhNhanDien);
    mainLayout->addLayout(form);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnXacNhan = new QPushButton("Dang Ky");
    btnHuy     = new QPushButton("Huy");
    btnLayout->addWidget(btnXacNhan);
    btnLayout->addWidget(btnHuy);
    mainLayout->addLayout(btnLayout);

    connect(txtSDT, &QLineEdit::textChanged, this, &RegisterDialog::onSDTChanged);
    connect(btnXacNhan, &QPushButton::clicked, this, &RegisterDialog::onDangKy);
    connect(btnHuy, &QPushButton::clicked, this, &QDialog::reject);
    connect(txtSDT, &QLineEdit::returnPressed, this, &RegisterDialog::onDangKy);
}

void RegisterDialog::onSDTChanged(const QString& text)
{
    string soDuoi;
    ThanhPho* tp = tachSDT(text.trimmed().toStdString(), soDuoi);
    if (tp != nullptr) {
        lblTinhNhanDien->setText(
            QString("<b>%1</b> (Ma vung: <b>%2</b> | So duoi: <b>%3</b>)")
                .arg(QString::fromStdString(tp->getTenTinh()))
                .arg(QString::fromStdString(tp->getMaVung()))
                .arg(QString::fromStdString(soDuoi))
        );
    } else {
        lblTinhNhanDien->setText("<i>Chua nhan dien duoc ma vung hop le</i>");
    }
}

void RegisterDialog::onDangKy()
{
    QString u   = txtUser->text().trimmed();
    QString p   = txtPass->text();
    QString cp  = txtConfirmPass->text();
    QString sdt = txtSDT->text().trimmed();

    if (u.isEmpty() || p.isEmpty() || cp.isEmpty() || sdt.isEmpty()) {
        QMessageBox::warning(this, "Thieu thong tin", "Vui long nhap day du tai khoan, mat khau va so dien thoai!");
        return;
    }
    if (u.contains("|") || p.contains("|")) {
        QMessageBox::warning(this, "Khong hop le", "Tai khoan va mat khau khong duoc chua ky tu '|'.");
        return;
    }
    if (p != cp) {
        QMessageBox::warning(this, "Loi", "Mat khau xac nhan khong khop!");
        return;
    }

    string soDuoi;
    ThanhPho* tp = tachSDT(sdt.toStdString(), soDuoi);
    if (tp == nullptr) {
        QMessageBox::critical(this, "Sai dinh dang", "So dien thoai khong hop le hoac khong khop ma vung tinh/thanh pho nao!");
        return;
    }

    if (tp->kiemTraTonTai(soDuoi)
        || QuanLyTaiKhoan::getInstance().kiemTraThueBaoDaCoTaiKhoan(tp->getMaVung(), soDuoi)) {
        QMessageBox::critical(this, "Trung so", "So dien thoai nay da ton tai trong he thong!");
        return;
    }

    ThueBaoCoDinh* tbMoi = new ThueBaoCaNhan("", "", "", soDuoi);
    if (!tp->themThueBao(tbMoi)) {
        delete tbMoi;
        QMessageBox::critical(this, "Loi", "Khong the tao thue bao moi!");
        return;
    }

    if (!QuanLyTaiKhoan::getInstance().dangKyUser(u.toStdString(), p.toStdString(), tp->getMaVung(), soDuoi)) {
        tp->xoaThueBao(soDuoi);
        QMessageBox::critical(this, "That bai", "Ten dang nhap da ton tai!");
        return;
    }

    QuanLyDanhBa::getInstance().ghiFile();
    QMessageBox::information(this, "Thanh cong",
        QString("Dang ky thanh cong!\nTinh/TP: %1 | SĐT: (%2) %3\nVui long dang nhap de cap nhat thong tin ca nhan.")
            .arg(QString::fromStdString(tp->getTenTinh()))
            .arg(QString::fromStdString(tp->getMaVung()))
            .arg(QString::fromStdString(soDuoi)));
    accept();
}