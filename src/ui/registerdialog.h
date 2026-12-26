#ifndef REGISTERDIALOG_H
#define REGISTERDIALOG_H

#include <QtWidgets>

class RegisterDialog : public QDialog
{
    Q_OBJECT

private:
    QLineEdit *txtUser;
    QLineEdit *txtPass;
    QLineEdit *txtConfirmPass;
    QLineEdit *txtSDT;
    QLabel    *lblTinhNhanDien;

private slots:
    void onDangKy();
    void onSDTChanged(const QString& text);

public:
    explicit RegisterDialog(QWidget *parent = nullptr);
};

#endif