#include "NguoiDung.h"
#include <fstream>
#include <sstream>

static string getPathTaiKhoan()
{
    ifstream f1("data/TaiKhoan.dat");
    ifstream f2("data/DanhBa.dat");
    if (f1.good() || f2.good()) return "data/TaiKhoan.dat";
    return "C:/Users/Win/Desktop/PBL2/data/TaiKhoan.dat";
}

NguoiDung::NguoiDung(const string& user, const string& pass)
    : tenDangNhap(user), matKhau(pass) {}

NguoiDung::~NguoiDung() {}

string NguoiDung::taoChuoi() const
{
    return tenDangNhap + "|" + matKhau + "|" + getVaiTro();
}

NguoiDung* NguoiDung::tuChuoi(const string& line)
{
    stringstream ss(line);
    string user, pass, role, mv, sd;
    getline(ss, user, '|');
    getline(ss, pass, '|');
    getline(ss, role, '|');

    if (user.empty() || pass.empty()) return nullptr;
    if (role == "ADMIN") return new Admin(user, pass);
    if (role == "USER") {
        getline(ss, mv, '|');
        getline(ss, sd, '|');
        return new User(user, pass, mv, sd);
    }
    return nullptr;
}

Admin::Admin(const string& user, const string& pass)
    : NguoiDung(user, pass) {}

User::User(const string& user, const string& pass, const string& mv, const string& sd)
    : NguoiDung(user, pass), maVung(mv), soDuoi(sd) {}

string User::taoChuoi() const
{
    return tenDangNhap + "|" + matKhau + "|USER|" + maVung + "|" + soDuoi;
}

QuanLyTaiKhoan::QuanLyTaiKhoan()
{
    docFile();
}

QuanLyTaiKhoan::~QuanLyTaiKhoan()
{
    for (int i = 0; i < dsTaiKhoan.size(); i++) delete dsTaiKhoan[i];
    dsTaiKhoan.clear();
}

void QuanLyTaiKhoan::docFile()
{
    ifstream in(getPathTaiKhoan());
    if (in) {
        string line;
        while (getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;
            NguoiDung* nd = NguoiDung::tuChuoi(line);
            if (nd != nullptr) dsTaiKhoan.push_back(nd);
        }
        in.close();
    }

    if (dsTaiKhoan.empty()) {
        dsTaiKhoan.push_back(new Admin("admin", "123456"));
        dsTaiKhoan.push_back(new User("user", "123456", "028", "39304321"));
        ghiFile();
    }
}

void QuanLyTaiKhoan::ghiFile()
{
    ofstream out(getPathTaiKhoan());
    if (!out) return;
    for (int i = 0; i < dsTaiKhoan.size(); i++) out << dsTaiKhoan[i]->taoChuoi() << "\n";
    
    out.close();
}

NguoiDung* QuanLyTaiKhoan::dangNhap(const string& user, const string& pass)
{
    for (int i = 0; i < dsTaiKhoan.size(); i++) if (dsTaiKhoan[i]->getTenDangNhap() == user && dsTaiKhoan[i]->getMatKhau() == pass) return dsTaiKhoan[i]->clone();
        
    return nullptr;
}

bool QuanLyTaiKhoan::kiemTraThueBaoDaCoTaiKhoan(const string& maVung, const string& soDuoi) const
{
    for (int i = 0; i < dsTaiKhoan.size(); i++) if (dsTaiKhoan[i]->getVaiTro() == "USER" && dsTaiKhoan[i]->getMaVung() == maVung && dsTaiKhoan[i]->getSoDuoi() == soDuoi) return true;
        
    return false;
}

bool QuanLyTaiKhoan::dangKyUser(const string& user, const string& pass, const string& maVung, const string& soDuoi)
{
    if (user.empty() || pass.empty() || maVung.empty() || soDuoi.empty()) return false;
    for (int i = 0; i < dsTaiKhoan.size(); i++) if (dsTaiKhoan[i]->getTenDangNhap() == user) return false;
    
    if (kiemTraThueBaoDaCoTaiKhoan(maVung, soDuoi)) return false;

    dsTaiKhoan.push_back(new User(user, pass, maVung, soDuoi));
    ghiFile();
    return true;
}

void QuanLyTaiKhoan::capNhatSoDuoiLienKet(const string& maVung, const string& soDuoiCu, const string& soDuoiMoi)
{
    bool coThayDoi = false;
    for (int i = 0; i < dsTaiKhoan.size(); i++) {
        if (dsTaiKhoan[i]->getVaiTro() == "USER" && dsTaiKhoan[i]->getMaVung() == maVung && dsTaiKhoan[i]->getSoDuoi() == soDuoiCu) {
            dsTaiKhoan[i]->setSoDuoi(soDuoiMoi);
            coThayDoi = true;
        }
    }
    if (coThayDoi) ghiFile();
}

void QuanLyTaiKhoan::huyLienKetThueBao(const string& maVung, const string& soDuoi)
{
    bool coThayDoi = false;
    for (int i = 0; i < dsTaiKhoan.size(); ) {
        if (dsTaiKhoan[i]->getVaiTro() == "USER" && dsTaiKhoan[i]->getMaVung() == maVung && dsTaiKhoan[i]->getSoDuoi() == soDuoi) {
            delete dsTaiKhoan[i];
            dsTaiKhoan.erase(i);
            coThayDoi = true;
        } else {
            i++;
        }
    }
    if (coThayDoi) ghiFile();
}

void QuanLyTaiKhoan::huyLienKetTheoMaVung(const string& maVung)
{
    bool coThayDoi = false;
    for (int i = 0; i < dsTaiKhoan.size(); ) {
        if (dsTaiKhoan[i]->getVaiTro() == "USER" && dsTaiKhoan[i]->getMaVung() == maVung) {
            delete dsTaiKhoan[i];
            dsTaiKhoan.erase(i);
            coThayDoi = true;
        } else i++;
    }
    if (coThayDoi) ghiFile();
}