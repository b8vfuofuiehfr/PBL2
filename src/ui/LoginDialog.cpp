#include "LoginDialog.h"
#include "RegisterDialog.h"

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent), nguoiDung(nullptr)
{
    setWindowTitle("DANG NHAP HE THONG DANH BA (PBL2)");
    resize(380, 180);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QLabel *lblTitle = new QLabel("<b style='font-size:11pt;'>HE THONG QUAN LY DANH BA DIEN THOAI</b>");
    lblTitle->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(lblTitle);

    QFormLayout *form = new QFormLayout();
    txtUser = new QLineEdit();
    txtUser->setPlaceholderText("Ten dang nhap hoac SĐT (kem ma vung)");
    txtPass = new QLineEdit();
    txtPass->setPlaceholderText("Mat khau");
    txtPass->setEchoMode(QLineEdit::Password);
    form->addRow("Tai khoan:", txtUser);
    form->addRow("Mat khau:", txtPass);
    mainLayout->addLayout(form);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    QPushButton *btnDangNhap = new QPushButton("Dang Nhap");
    QPushButton *btnMoDangKy = new QPushButton("Dang Ky Tai Khoan");
    btnLayout->addWidget(btnDangNhap);
    btnLayout->addWidget(btnMoDangKy);
    mainLayout->addLayout(btnLayout);

    connect(btnDangNhap, &QPushButton::clicked, this, &LoginDialog::onDangNhap);
    connect(btnMoDangKy, &QPushButton::clicked, this, &LoginDialog::onMoDangKy);
    connect(txtPass, &QLineEdit::returnPressed, this, &LoginDialog::onDangNhap);
}

NguoiDung* LoginDialog::takeNguoiDung()
{
    NguoiDung* temp = nguoiDung;
    nguoiDung = nullptr;
    return temp;
}

void LoginDialog::onDangNhap()
{
    QString u = txtUser->text().trimmed(), p = txtPass->text();
    if (u.isEmpty() || p.isEmpty()) {
        QMessageBox::warning(this, "Thieu thong tin", "Vui long nhap day du tai khoan va mat khau!");
        return;
    }

    NguoiDung* nd = QuanLyTaiKhoan::getInstance().dangNhap(u.toStdString(), p.toStdString());
    if (!nd) {
        QMessageBox::critical(this, "Loi", "Sai ten dang nhap hoac mat khau!");
        return;
    }

    delete nguoiDung;
    nguoiDung = nd;
    accept();
}

void LoginDialog::onMoDangKy()
{
    RegisterDialog(this).exec();
}