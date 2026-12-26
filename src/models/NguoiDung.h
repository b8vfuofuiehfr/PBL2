#ifndef NGUOIDUNG_H
#define NGUOIDUNG_H

#include "Vector.h"
#include <string>

class QuanLyDanhBa;

class NguoiDung
{
protected:
    std::string tenDangNhap;
    std::string matKhau;

public:
    NguoiDung(const std::string& user, const std::string& pass) : tenDangNhap(user), matKhau(pass) {}
    virtual ~NguoiDung() = default;

    const std::string& getTenDangNhap() const { return tenDangNhap; }
    const std::string& getMatKhau() const { return matKhau; }
    void setTenDangNhap(const std::string& user) { tenDangNhap = user; }

    virtual const char* getVaiTro() const = 0;
    virtual bool coQuyenChinhSua() const = 0;
    virtual NguoiDung* clone() const = 0;

    virtual const std::string& getMaVung() const { static const std::string r; return r; }
    virtual const std::string& getSoDuoi() const { static const std::string r; return r; }
    virtual void setSoDuoi(const std::string&) {}

    virtual std::string taoChuoi() const;
    static NguoiDung* tuChuoi(const std::string& line);
};

class Admin : public NguoiDung
{
public:
    Admin(const std::string& user, const std::string& pass) : NguoiDung(user, pass) {}
    const char* getVaiTro() const override { return "ADMIN"; }
    bool coQuyenChinhSua() const override { return true; }
    NguoiDung* clone() const override { return new Admin(*this); }
};

class User : public NguoiDung
{
private:
    std::string maVung;
    std::string soDuoi;

public:
    User(const std::string& user, const std::string& pass, const std::string& mv = "", const std::string& sd = "")
        : NguoiDung(user, pass), maVung(mv), soDuoi(sd) {}
    const char* getVaiTro() const override { return "USER"; }
    bool coQuyenChinhSua() const override { return false; }
    NguoiDung* clone() const override { return new User(*this); }

    const std::string& getMaVung() const override { return maVung; }
    const std::string& getSoDuoi() const override { return soDuoi; }
    void setSoDuoi(const std::string& sd) override { soDuoi = sd; }

    std::string taoChuoi() const override;
};

class QuanLyTaiKhoan
{
private:
    Vector<NguoiDung*> dsTaiKhoan;
    QuanLyTaiKhoan();
    ~QuanLyTaiKhoan();

    void docFile();
    void ghiFile();

    template <typename Pred>
    void xoaTaiKhoanNeu(Pred dieuKien)
    {
        int writeIdx = 0;
        bool coThayDoi = false;
        for (int i = 0; i < dsTaiKhoan.size(); i++) {
            if (dieuKien(dsTaiKhoan[i])) {
                delete dsTaiKhoan[i];
                coThayDoi = true;
            } else {
                dsTaiKhoan[writeIdx++] = dsTaiKhoan[i];
            }
        }
        if (coThayDoi) {
            dsTaiKhoan.truncate(writeIdx);
            ghiFile();
        }
    }

public:
    QuanLyTaiKhoan(const QuanLyTaiKhoan&) = delete;
    QuanLyTaiKhoan& operator=(const QuanLyTaiKhoan&) = delete;

    static QuanLyTaiKhoan& getInstance() {
        static QuanLyTaiKhoan instance;
        return instance;
    }

    NguoiDung* dangNhap(const std::string& user, const std::string& pass);
    bool kiemTraThueBaoDaCoTaiKhoan(const std::string& maVung, const std::string& soDuoi) const;
    bool dangKyUser(const std::string& user, const std::string& pass, const std::string& maVung, const std::string& soDuoi);
    std::string taoTaiKhoanMacDinh(const std::string& maVung, const std::string& soDuoi, const std::string& tenDonVi = "");
    void dongBoVoiDanhBa(QuanLyDanhBa& qlDB);

    void capNhatSoDuoiLienKet(const std::string& maVung, const std::string& soDuoiCu, const std::string& soDuoiMoi);
    void huyLienKetThueBao(const std::string& maVung, const std::string& soDuoi);
    void huyLienKetNhieuThueBao(const std::string& maVung, const Vector<std::string>& dsSoDuoi);
    void huyLienKetTheoMaVung(const std::string& maVung);
};

#endif