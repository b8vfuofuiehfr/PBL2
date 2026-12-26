#ifndef DANHBAWINDOW_H
#define DANHBAWINDOW_H

#include <QtWidgets>
#include <string>

class NguoiDung;
class ThanhPho;

// ================= LOP TRU TUONG (ABSTRACT CLASS) =================
class DanhBaWindow : public QMainWindow
{
    Q_OBJECT

protected:
    NguoiDung* currentUser;
    bool isLoggingOut;

    QVBoxLayout  *mainLayout;
    QHBoxLayout  *topLayout;
    QLabel       *lblThongKe;
    QComboBox    *cbTinh;
    QLineEdit    *txtTimKiem;
    QTableWidget *tableDanhBa;

    void khoiTao();
    void thietLapGiaoDienChung();
    virtual void thietLapChucNangRieng() = 0;

    ThanhPho* getTinhHienTai() const;
    void taiDanhSachTinh(const std::string& tinhChon = "");
    void hienThiLenBang(const std::string& tenTinh);
    bool kiemTraHopLe(const QStringList& fields, const QString& thongBaoThieu);
    void capNhatNhanDinhDanh(int index, QLabel* lbl, QLineEdit* txt);
    void closeEvent(QCloseEvent *event) override;

signals:
    void dangXuat();

protected slots:
    void onDangXuat();
    void onChonTinh(int index);
    void onTimKiem();
    void onSapXep();
    void onThongKe();

public:
    DanhBaWindow(NguoiDung* user, QWidget *parent = nullptr);
    virtual ~DanhBaWindow();
};

class AdminWindow : public DanhBaWindow
{
    Q_OBJECT

private:
    QComboBox *cbLoai;
    QLineEdit *txtTen;
    QLabel    *lblDinhDanh;
    QLineEdit *txtDinhDanh;
    QLineEdit *txtDiaChi;
    QLineEdit *txtSoDuoi;

    void lamMoiForm();
    bool layThongTinForm(std::string& ten, std::string& dd, std::string& dc, std::string& sd, const QString& thongBaoThieu);

protected:
    void thietLapChucNangRieng() override;

private slots:
    void onThemTinh();
    void onXoaTinh();
    void onThemThueBao();
    void onSuaThueBao();
    void onXoaThueBao();
    void onXoaTrung();
    void onChonDong(int row, int column);

public:
    AdminWindow(NguoiDung* user, QWidget *parent = nullptr);
};

class UserWindow : public DanhBaWindow
{
    Q_OBJECT

private:
    QLabel      *lblThongTinSoHuu;
    QComboBox   *cbLoaiCuaToi;
    QLineEdit   *txtTenCuaToi;
    QLabel      *lblDinhDanhCuaToi;
    QLineEdit   *txtDinhDanhCuaToi;
    QLineEdit   *txtDiaChiCuaToi;
    QPushButton *btnCapNhatCuaToi;

    void taiThongTinThueBaoCuaToi(bool chonTinh = true);

protected:
    void thietLapChucNangRieng() override;

private slots:
    void onCapNhatCuaToi();

public:
    UserWindow(NguoiDung* user, QWidget *parent = nullptr);
};

#endif