#include "QuanLyDanhBa.h"
#include <fstream>
#include <sstream>

static string getDataPath(const string& fileName)
{
    ifstream f1("data/Tinh.dat");
    ifstream f2("data/DanhBa.dat");
    if (f1.good() || f2.good()) return "data/" + fileName;
    return "C:/Users/Win/Desktop/PBL2/data/" + fileName;
}

QuanLyDanhBa::QuanLyDanhBa()
{
    docFile();
}

QuanLyDanhBa::~QuanLyDanhBa()
{
    for (int i = 0; i < dsThanhPho.size(); i++) delete dsThanhPho[i];
    
    dsThanhPho.clear();
}

ThanhPho* QuanLyDanhBa::timThanhPho(const string& tenTinh)
{
    for (int i = 0; i < dsThanhPho.size(); i++) if (dsThanhPho[i]->getTenTinh() == tenTinh) return dsThanhPho[i];
    
    return nullptr;
}

ThanhPho* QuanLyDanhBa::timThanhPhoTheoMaVung(const string& maVung)
{
    for (int i = 0; i < dsThanhPho.size(); i++) if (dsThanhPho[i]->getMaVung() == maVung) return dsThanhPho[i];
    
    return nullptr;
}

void QuanLyDanhBa::docFile()
{
    for (int i = 0; i < dsThanhPho.size(); i++) delete dsThanhPho[i];
    dsThanhPho.clear();

    // 1. Doc danh sach tinh & ma vung tu Tinh.dat
    ifstream inTinh(getDataPath("Tinh.dat"));
    if (inTinh) {
        string line;
        while (getline(inTinh, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;

            stringstream ss(line);
            string ten, mv;
            getline(ss, ten, '|');
            getline(ss, mv, '|');

            if (!ten.empty() && !mv.empty()
                && timThanhPho(ten) == nullptr
                && timThanhPhoTheoMaVung(mv) == nullptr) {
                dsThanhPho.push_back(new ThanhPho(ten, mv));
            }
        }
        inTinh.close();
    }

    ifstream inDB(getDataPath("DanhBa.dat"));
    if (inDB) {
        string line;
        while (getline(inDB, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;

            stringstream ss(line);
            string mv, phanDuoi;
            getline(ss, mv, '|');
            getline(ss, phanDuoi);

            ThanhPho* tp = timThanhPhoTheoMaVung(mv);
            if (tp != nullptr) {
                ThueBaoCoDinh* tb = ThueBaoCoDinh::chinhsuadata(phanDuoi);
                if (tb != nullptr) tp->themThueBaoTuFile(tb);
            }
        }
        inDB.close();
    }
}

void QuanLyDanhBa::ghiFile()
{
    ofstream outTinh(getDataPath("Tinh.dat"));
    if (outTinh) {
        for (int i = 0; i < dsThanhPho.size(); i++) {
            outTinh << dsThanhPho[i]->getTenTinh() << "|" << dsThanhPho[i]->getMaVung() << "\n";
        }
        outTinh.close();
    }

    ofstream outDB(getDataPath("DanhBa.dat"));
    if (outDB) {
        for (int i = 0; i < dsThanhPho.size(); i++) {
            const string& mv = dsThanhPho[i]->getMaVung();
            const auto& dsTB = dsThanhPho[i]->getDanhSachThueBao();
            for (int j = 0; j < dsTB.size(); j++) {
                outDB << mv << "|" << dsTB[j]->taochuoi() << "\n";
            }
        }
        outDB.close();
    }
}

bool QuanLyDanhBa::themTinh(const string& tenTinh, const string& maVung)
{
    if (tenTinh.empty() || maVung.empty()) return false;
    if (timThanhPho(tenTinh) != nullptr || timThanhPhoTheoMaVung(maVung) != nullptr) return false;

    dsThanhPho.push_back(new ThanhPho(tenTinh, maVung));
    ghiFile();
    return true;
}

void QuanLyDanhBa::xoaTinh(const string& tenTinh)
{
    for (int i = 0; i < dsThanhPho.size(); i++) {
        if (dsThanhPho[i]->getTenTinh() == tenTinh) {
            delete dsThanhPho[i];
            dsThanhPho.erase(i);
            ghiFile();
            return;
        }
    }
}