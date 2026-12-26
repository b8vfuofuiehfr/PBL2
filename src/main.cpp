#include <QApplication>
#include "LoginDialog.h"
#include "DanhBaWindow.h"
#include "QuanLyDanhBa.h"

class AppController : public QObject
{
public:
    bool moDangNhap()
    {
        LoginDialog login;
        if (login.exec() != QDialog::Accepted) {
            QApplication::quit();
            return false;
        }

        NguoiDung* nd = login.takeNguoiDung();
        DanhBaWindow* w = (nd && nd->coQuyenChinhSua())
            ? static_cast<DanhBaWindow*>(new AdminWindow(nd))
            : static_cast<DanhBaWindow*>(new UserWindow(nd));

        w->setAttribute(Qt::WA_DeleteOnClose);
        connect(w, &DanhBaWindow::dangXuat, this, &AppController::moDangNhap, Qt::QueuedConnection);
        w->show();
        return true;
    }
};

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setQuitOnLastWindowClosed(false);

    QuanLyTaiKhoan::getInstance().dongBoVoiDanhBa(QuanLyDanhBa::getInstance());

    AppController controller;
    return controller.moDangNhap() ? a.exec() : 0;
}