#include "NguoiDung.h"
#include "Algorithm.h"
#include "QuanLyDanhBa.h"
#include <fstream>

using std::ifstream;
using std::ofstream;
using std::string;

static const string& getPathTaiKhoan()
{
    static const string path = []() -> string {
        if (ifstream("data/TaiKhoan.dat").good() || ifstream("data/DanhBa.dat").good())
            return "data/TaiKhoan.dat";
        return "C:/Users/Win/Desktop/PBL2/data/TaiKhoan.dat";
    }();
    return path;
}

static string tachTruong(const string& line, size_t& pos)
{
    if (pos > line.size()) return "";
    size_t sep = line.find('|', pos);
    if (sep == string::npos) {
        string out = line.substr(pos);
        pos = line.size() + 1;
        return out;
    }
    string out = line.substr(pos, sep - pos);
    pos = sep + 1;
    return out;
}

static string chuanHoaTenDangNhap(const string& ten)
{
    struct MapViet { const char* utf8; char ascii; };
    static const MapViet BANG_DAU[] = {
        {"á",'a'},{"à",'a'},{"ả",'a'},{"ã",'a'},{"ạ",'a'},{"ă",'a'},{"ắ",'a'},{"ằ",'a'},{"ẳ",'a'},{"ẵ",'a'},{"ặ",'a'},{"â",'a'},{"ấ",'a'},{"ầ",'a'},{"ẩ",'a'},{"ẫ",'a'},{"ậ",'a'},
        {"Á",'a'},{"À",'a'},{"Ả",'a'},{"Ã",'a'},{"Ạ",'a'},{"Ă",'a'},{"Ắ",'a'},{"Ằ",'a'},{"Ẳ",'a'},{"Ẵ",'a'},{"Ặ",'a'},{"Â",'a'},{"Ấ",'a'},{"Ầ",'a'},{"Ẩ",'a'},{"Ẫ",'a'},{"Ậ",'a'},
        {"đ",'d'},{"Đ",'d'},
        {"é",'e'},{"è",'e'},{"ẻ",'e'},{"ẽ",'e'},{"ẹ",'e'},{"ê",'e'},{"ế",'e'},{"ề",'e'},{"ể",'e'},{"ễ",'e'},{"ệ",'e'},
        {"É",'e'},{"È",'e'},{"Ẻ",'e'},{"Ẽ",'e'},{"Ẹ",'e'},{"Ê",'e'},{"Ế",'e'},{"Ề",'e'},{"Ể",'e'},{"Ễ",'e'},{"Ệ",'e'},
        {"í",'i'},{"ì",'i'},{"ỉ",'i'},{"ĩ",'i'},{"ị",'i'},{"Í",'i'},{"Ì",'i'},{"Ỉ",'i'},{"Ĩ",'i'},{"Ị",'i'},
        {"ó",'o'},{"ò",'o'},{"ỏ",'o'},{"õ",'o'},{"ọ",'o'},{"ô",'o'},{"ố",'o'},{"ồ",'o'},{"ổ",'o'},{"ỗ",'o'},{"ộ",'o'},{"ơ",'o'},{"ớ",'o'},{"ờ",'o'},{"ở",'o'},{"ỡ",'o'},{"ợ",'o'},
        {"Ó",'o'},{"Ò",'o'},{"Ỏ",'o'},{"Õ",'o'},{"Ọ",'o'},{"Ô",'o'},{"Ố",'o'},{"Ồ",'o'},{"Ổ",'o'},{"Ỗ",'o'},{"Ộ",'o'},{"Ơ",'o'},{"Ớ",'o'},{"Ờ",'o'},{"Ở",'o'},{"Ỡ",'o'},{"Ợ",'o'},
        {"ú",'u'},{"ù",'u'},{"ủ",'u'},{"ũ",'u'},{"ụ",'u'},{"ư",'u'},{"ứ",'u'},{"ừ",'u'},{"ử",'u'},{"ữ",'u'},{"ự",'u'},
        {"Ú",'u'},{"Ù",'u'},{"Ủ",'u'},{"Ũ",'u'},{"Ụ",'u'},{"Ư",'u'},{"Ứ",'u'},{"Ừ",'u'},{"Ử",'u'},{"Ữ",'u'},{"Ự",'u'},
        {"ý",'y'},{"ỳ",'y'},{"ỷ",'y'},{"ỹ",'y'},{"ỵ",'y'},{"Ý",'y'},{"Ỳ",'y'},{"Ỷ",'y'},{"Ỹ",'y'},{"Ỵ",'y'}
    };

    string kq;
    kq.reserve(ten.size());
    for (size_t i = 0; i < ten.size(); ) {
        unsigned char c = static_cast<unsigned char>(ten[i]);
        if (c < 128) {
            if (c >= 'A' && c <= 'Z') kq += static_cast<char>(c - 'A' + 'a');
            else if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) kq += static_cast<char>(c);
            i++;
        } else {
            bool khop = false;
            for (const MapViet& m : BANG_DAU) {
                size_t len = 0;
                while (m.utf8[len] != '\0') len++;
                if (i + len <= ten.size() && ten.compare(i, len, m.utf8) == 0) {
                    kq += m.ascii;
                    i += len;
                    khop = true;
                    break;
                }
            }
            if (!khop) i++;
        }
    }
    return kq;
}

string NguoiDung::taoChuoi() const
{
    return tenDangNhap + "|" + matKhau + "|" + getVaiTro();
}

NguoiDung* NguoiDung::tuChuoi(const string& line)
{
    size_t pos = 0;
    string user = tachTruong(line, pos);
    string pass = tachTruong(line, pos);
    string role = tachTruong(line, pos);

    if (user.empty() || pass.empty()) return nullptr;
    if (role == "ADMIN") return new Admin(user, pass);
    if (role == "USER") {
        string mv = tachTruong(line, pos);
        string sd = tachTruong(line, pos);
        return new User(user, pass, mv, sd);
    }
    return nullptr;
}

string User::taoChuoi() const
{
    return NguoiDung::taoChuoi() + "|" + maVung + "|" + soDuoi;
}

QuanLyTaiKhoan::QuanLyTaiKhoan() { docFile(); }

QuanLyTaiKhoan::~QuanLyTaiKhoan()
{
    for (int i = 0; i < dsTaiKhoan.size(); i++) delete dsTaiKhoan[i];
    dsTaiKhoan.clear();
}

void QuanLyTaiKhoan::docFile()
{
    ifstream in(getPathTaiKhoan());
    string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        if (NguoiDung* nd = NguoiDung::tuChuoi(line)) dsTaiKhoan.push_back(nd);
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
    for (int i = 0; i < dsTaiKhoan.size() && out; i++) {
        out << dsTaiKhoan[i]->taoChuoi() << '\n';
    }
}

NguoiDung* QuanLyTaiKhoan::dangNhap(const string& user, const string& pass)
{
    for (int i = 0; i < dsTaiKhoan.size(); i++) {
        if (dsTaiKhoan[i]->getMatKhau() != pass) continue;
        bool khopTen = (dsTaiKhoan[i]->getTenDangNhap() == user);
        bool khopSDT = (!dsTaiKhoan[i]->coQuyenChinhSua()
                        && (dsTaiKhoan[i]->getMaVung() + dsTaiKhoan[i]->getSoDuoi()) == user);
        if (khopTen || khopSDT) return dsTaiKhoan[i]->clone();
    }
    return nullptr;
}

bool QuanLyTaiKhoan::kiemTraThueBaoDaCoTaiKhoan(const string& maVung, const string& soDuoi) const
{
    for (int i = 0; i < dsTaiKhoan.size(); i++) {
        if (!dsTaiKhoan[i]->coQuyenChinhSua() && dsTaiKhoan[i]->getMaVung() == maVung && dsTaiKhoan[i]->getSoDuoi() == soDuoi)
            return true;
    }
    return false;
}

bool QuanLyTaiKhoan::dangKyUser(const string& user, const string& pass, const string& maVung, const string& soDuoi)
{
    if (user.empty() || pass.empty() || maVung.empty() || soDuoi.empty()) return false;
    for (int i = 0; i < dsTaiKhoan.size(); i++) {
        if (dsTaiKhoan[i]->getTenDangNhap() == user) return false;
        if (!dsTaiKhoan[i]->coQuyenChinhSua() && dsTaiKhoan[i]->getMaVung() == maVung && dsTaiKhoan[i]->getSoDuoi() == soDuoi)
            return false;
    }
    dsTaiKhoan.push_back(new User(user, pass, maVung, soDuoi));
    ghiFile();
    return true;
}

string QuanLyTaiKhoan::taoTaiKhoanMacDinh(const string& maVung, const string& soDuoi, const string& tenDonVi)
{
    if (maVung.empty() || soDuoi.empty() || kiemTraThueBaoDaCoTaiKhoan(maVung, soDuoi)) return "";

    string base = chuanHoaTenDangNhap(tenDonVi);
    if (base.empty()) base = maVung + soDuoi;

    string uname = base;
    int suffix = 2;
    while (true) {
        bool trung = false;
        for (int i = 0; i < dsTaiKhoan.size(); i++) {
            if (dsTaiKhoan[i]->getTenDangNhap() == uname) { trung = true; break; }
        }
        if (!trung) break;
        uname = base + std::to_string(suffix++);
    }

    if (dangKyUser(uname, "123456", maVung, soDuoi)) return uname;
    return "";
}

void QuanLyTaiKhoan::dongBoVoiDanhBa(QuanLyDanhBa& qlDB)
{
    bool coThayDoi = false;

    // 1. Don tai khoan USER mo coi (khong con thue bao) hoac trung lien ket (mv, sd)
    Vector<string> dsKhoaDaCo(dsTaiKhoan.size());
    Vector<string> dsTenDaCo(dsTaiKhoan.size());
    int writeIdx = 0;

    for (int i = 0; i < dsTaiKhoan.size(); i++) {
        NguoiDung* nd = dsTaiKhoan[i];
        if (nd->coQuyenChinhSua()) {
            dsTaiKhoan[writeIdx++] = nd;
            dsTenDaCo.push_back(nd->getTenDangNhap());
            continue;
        }

        ThanhPho* tp = qlDB.timThanhPhoTheoMaVung(nd->getMaVung());
        bool hopLe = (tp != nullptr && tp->kiemTraTonTai(nd->getSoDuoi()));
        string khoa = nd->getMaVung() + "|" + nd->getSoDuoi();

        if (hopLe) {
            for (int k = 0; k < dsKhoaDaCo.size(); k++) {
                if (dsKhoaDaCo[k] == khoa) { hopLe = false; break; }
            }
        }

        if (hopLe) {
            dsTaiKhoan[writeIdx++] = nd;
            dsKhoaDaCo.push_back(khoa);
            dsTenDaCo.push_back(nd->getTenDangNhap());
        } else {
            delete nd;
            coThayDoi = true;
        }
    }
    dsTaiKhoan.truncate(writeIdx);

    quickSort(dsKhoaDaCo);
    quickSort(dsTenDaCo);

    // 2. Tao bu tai khoan mac dinh (ten khong dau viet lien) cho cac thue bao chua co USER
    const auto& dsTP = qlDB.getDanhSachThanhPho();
    int tongThueBao = 0;
    for (int i = 0; i < dsTP.size(); i++) tongThueBao += dsTP[i]->getTongThueBao();
    dsTaiKhoan.reserve(dsTaiKhoan.size() + tongThueBao);

    Vector<string> dsTenMoi(tongThueBao);
    auto trungTenDangNhap = [&](const string& uname) {
        if (binarySearch(dsTenDaCo, uname) != -1) return true;
        for (int k = 0; k < dsTenMoi.size(); k++) {
            if (dsTenMoi[k] == uname) return true;
        }
        return false;
    };

    for (int i = 0; i < dsTP.size(); i++) {
        const string& mv = dsTP[i]->getMaVung();
        const auto& dsTB = dsTP[i]->getDanhSachThueBao();
        Vector<string> daTaoTrongTinh(dsTB.size());

        for (int j = 0; j < dsTB.size(); j++) {
            const string& sd = dsTB[j]->getSoDuoi();
            string khoa = mv + "|" + sd;
            if (binarySearch(dsKhoaDaCo, khoa) != -1) continue;

            bool trungTrongTinh = false;
            for (int k = 0; k < daTaoTrongTinh.size(); k++) {
                if (daTaoTrongTinh[k] == sd) { trungTrongTinh = true; break; }
            }
            if (trungTrongTinh) continue;
            daTaoTrongTinh.push_back(sd);

            string base = chuanHoaTenDangNhap(dsTB[j]->getTenDonVi());
            if (base.empty()) base = mv + sd;

            string uname = base;
            int suffix = 2;
            while (trungTenDangNhap(uname)) {
                uname = base + std::to_string(suffix++);
            }

            dsTenMoi.push_back(uname);
            dsTaiKhoan.push_back(new User(uname, "123456", mv, sd));
            coThayDoi = true;
        }
    }

    if (coThayDoi) ghiFile();
}

void QuanLyTaiKhoan::capNhatSoDuoiLienKet(const string& maVung, const string& soDuoiCu, const string& soDuoiMoi)
{
    bool coThayDoi = false;
    string tenCuMacDinh = maVung + soDuoiCu;
    string tenMoiMacDinh = maVung + soDuoiMoi;

    for (int i = 0; i < dsTaiKhoan.size(); i++) {
        if (!dsTaiKhoan[i]->coQuyenChinhSua() && dsTaiKhoan[i]->getMaVung() == maVung && dsTaiKhoan[i]->getSoDuoi() == soDuoiCu) {
            dsTaiKhoan[i]->setSoDuoi(soDuoiMoi);
            if (dsTaiKhoan[i]->getTenDangNhap() == tenCuMacDinh) {
                bool trungTen = false;
                for (int k = 0; k < dsTaiKhoan.size(); k++) {
                    if (k != i && dsTaiKhoan[k]->getTenDangNhap() == tenMoiMacDinh) { trungTen = true; break; }
                }
                if (!trungTen) dsTaiKhoan[i]->setTenDangNhap(tenMoiMacDinh);
            }
            coThayDoi = true;
        }
    }
    if (coThayDoi) ghiFile();
}

void QuanLyTaiKhoan::huyLienKetThueBao(const string& maVung, const string& soDuoi)
{
    xoaTaiKhoanNeu([&](NguoiDung* nd) {
        return !nd->coQuyenChinhSua() && nd->getMaVung() == maVung && nd->getSoDuoi() == soDuoi;
    });
}

void QuanLyTaiKhoan::huyLienKetNhieuThueBao(const string& maVung, const Vector<string>& dsSoDuoi)
{
    if (dsSoDuoi.empty()) return;
    xoaTaiKhoanNeu([&](NguoiDung* nd) {
        if (nd->coQuyenChinhSua() || nd->getMaVung() != maVung) return false;
        const string& sd = nd->getSoDuoi();
        for (int j = 0; j < dsSoDuoi.size(); j++) {
            if (sd == dsSoDuoi[j]) return true;
        }
        return false;
    });
}

void QuanLyTaiKhoan::huyLienKetTheoMaVung(const string& maVung)
{
    xoaTaiKhoanNeu([&](NguoiDung* nd) {
        return !nd->coQuyenChinhSua() && nd->getMaVung() == maVung;
    });
}