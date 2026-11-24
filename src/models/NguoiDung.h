#ifndef NGUOIDUNG_H
#define NGUOIDUNG_H

#include "Vector.h"
#include <string>

using namespace std;

class NguoiDung
{
protected:
    string tenDangNhap;
    string matKhau;

public:
    NguoiDung(const string& user, const string& pass);
    virtual ~NguoiDung();

    const string& getTenDangNhap() const { return tenDangNhap; }
    const string& getMatKhau() const { return matKhau; }

    virtual string getVaiTro() const = 0;
    virtual bool coQuyenChinhSua() const = 0;
    virtual NguoiDung* clone() const = 0;

    virtual string getMaVung() const { return ""; }
    virtual string getSoDuoi() const { return ""; }
    virtual void setSoDuoi(const string&) {}

    virtual string taoChuoi() const;
    static NguoiDung* tuChuoi(const string& line);
};

class Admin : public NguoiDung
{
public:
    Admin(const string& user, const string& pass);
    string getVaiTro() const override { return "ADMIN"; }
    bool coQuyenChinhSua() const override { return true; }
    NguoiDung* clone() const override { return new Admin(*this); }
};

class User : public NguoiDung
{
private:
    string maVung;
    string soDuoi;

public:
    User(const string& user, const string& pass, const string& mv = "", const string& sd = "");
    string getVaiTro() const override { return "USER"; }
    bool coQuyenChinhSua() const override { return false; }
    NguoiDung* clone() const override { return new User(*this); }

    string getMaVung() const override { return maVung; }
    string getSoDuoi() const override { return soDuoi; }
    void setSoDuoi(const string& sd) override { soDuoi = sd; }

    string taoChuoi() const override;
};

class QuanLyTaiKhoan
{
private:
    Vector<NguoiDung*> dsTaiKhoan;
    QuanLyTaiKhoan();
    ~QuanLyTaiKhoan();

    void docFile();
    void ghiFile();

public:
    QuanLyTaiKhoan(const QuanLyTaiKhoan&) = delete;
    QuanLyTaiKhoan& operator=(const QuanLyTaiKhoan&) = delete;

    static QuanLyTaiKhoan& getInstance() {
        static QuanLyTaiKhoan instance;
        return instance;
    }

    NguoiDung* dangNhap(const string& user, const string& pass);
    bool kiemTraThueBaoDaCoTaiKhoan(const string& maVung, const string& soDuoi) const;
    bool dangKyUser(const string& user, const string& pass, const string& maVung, const string& soDuoi);

    void capNhatSoDuoiLienKet(const string& maVung, const string& soDuoiCu, const string& soDuoiMoi);
    void huyLienKetThueBao(const string& maVung, const string& soDuoi);
    void huyLienKetTheoMaVung(const string& maVung);
};

#endif