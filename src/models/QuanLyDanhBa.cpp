#include "QuanLyDanhBa.h"
#include <fstream>

using std::ifstream;
using std::ofstream;
using std::string;

static const string& getDataDir()
{
    static const string dir = []() -> string {
        if (ifstream("data/Tinh.dat").good() || ifstream("data/DanhBa.dat").good()) return "data/";
        return "C:/Users/Win/Desktop/PBL2/data/";
    }();
    return dir;
}

QuanLyDanhBa::QuanLyDanhBa() { docFile(); }

QuanLyDanhBa::~QuanLyDanhBa()
{
    for (int i = 0; i < dsThanhPho.size(); i++) delete dsThanhPho[i];
    dsThanhPho.clear();
}

ThanhPho* QuanLyDanhBa::timThanhPho(const string& tenTinh)
{
    for (int i = 0; i < dsThanhPho.size(); i++)
        if (dsThanhPho[i]->getTenTinh() == tenTinh) return dsThanhPho[i];
    return nullptr;
}

ThanhPho* QuanLyDanhBa::timThanhPhoTheoMaVung(const string& maVung)
{
    for (int i = 0; i < dsThanhPho.size(); i++)
        if (dsThanhPho[i]->getMaVung() == maVung) return dsThanhPho[i];
    return nullptr;
}

void QuanLyDanhBa::docFile()
{
    for (int i = 0; i < dsThanhPho.size(); i++) delete dsThanhPho[i];
    dsThanhPho.clear();

    const string& dataDir = getDataDir();
    string line;

    ifstream inTinh(dataDir + "Tinh.dat");
    if (inTinh) {
        dsThanhPho.reserve(64);
        while (std::getline(inTinh, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            size_t sep = line.find('|');
            if (sep == string::npos) continue;

            string ten = line.substr(0, sep);
            size_t sep2 = line.find('|', sep + 1);
            string mv = (sep2 == string::npos) ? line.substr(sep + 1) : line.substr(sep + 1, sep2 - sep - 1);

            if (!ten.empty() && !mv.empty() && !timThanhPho(ten) && !timThanhPhoTheoMaVung(mv))
                dsThanhPho.push_back(new ThanhPho(ten, mv));
        }
    }

    ifstream inDB(dataDir + "DanhBa.dat");
    ThanhPho* lastTP = nullptr;
    string lastMV;
    while (std::getline(inDB, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        size_t sep = line.find('|');
        if (sep == string::npos) continue;

        string mv = line.substr(0, sep);
        ThanhPho* tp = (lastTP && mv == lastMV) ? lastTP : timThanhPhoTheoMaVung(mv);
        if (tp) {
            lastTP = tp;
            lastMV = mv;
            if (ThueBaoCoDinh* tb = ThueBaoCoDinh::chinhsuadata(line.substr(sep + 1)))
                tp->themThueBaoTuFile(tb);
        }
    }
}

void QuanLyDanhBa::ghiFileTinh()
{
    ofstream out(getDataDir() + "Tinh.dat");
    for (int i = 0; i < dsThanhPho.size() && out; i++)
        out << dsThanhPho[i]->getTenTinh() << '|' << dsThanhPho[i]->getMaVung() << '\n';
}

void QuanLyDanhBa::ghiFileDanhBa()
{
    ofstream out(getDataDir() + "DanhBa.dat");
    if (!out) return;
    for (int i = 0; i < dsThanhPho.size(); i++) {
        const string& mv = dsThanhPho[i]->getMaVung();
        const auto& dsTB = dsThanhPho[i]->getDanhSachThueBao();
        for (int j = 0; j < dsTB.size(); j++)
            out << mv << '|' << dsTB[j]->taochuoi() << '\n';
    }
}

void QuanLyDanhBa::ghiFile()
{
    ghiFileTinh();
    ghiFileDanhBa();
}

bool QuanLyDanhBa::themTinh(const string& tenTinh, const string& maVung)
{
    if (tenTinh.empty() || maVung.empty() || timThanhPho(tenTinh) || timThanhPhoTheoMaVung(maVung))
        return false;
    dsThanhPho.push_back(new ThanhPho(tenTinh, maVung));
    ghiFileTinh();
    return true;
}

void QuanLyDanhBa::xoaTinh(const string& tenTinh)
{
    for (int i = 0; i < dsThanhPho.size(); i++) {
        if (dsThanhPho[i]->getTenTinh() == tenTinh) {
            bool coTB = dsThanhPho[i]->getTongThueBao() > 0;
            delete dsThanhPho[i];
            dsThanhPho.erase(i);
            ghiFileTinh();
            if (coTB) ghiFileDanhBa();
            return;
        }
    }
}