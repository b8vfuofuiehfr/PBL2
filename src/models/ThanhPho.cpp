#include "ThanhPho.h"

ThanhPho::ThanhPho(const string& ten, const string& mv)
    : tenTinh(ten), maVung(mv) {}

ThanhPho::~ThanhPho()
{
    for (int i = 0; i < dsThueBao.size(); i++) delete dsThueBao[i];
    dsThueBao.clear();
}

void ThanhPho::themThueBaoTuFile(ThueBaoCoDinh* tb)
{
    if (tb != nullptr) dsThueBao.push_back(tb);
}

int ThanhPho::partition(int low, int high, int tieuChi)
{
    ThueBaoCoDinh* pivot = dsThueBao[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        bool thoaMan = (dsThueBao[j]->getLoai() != pivot->getLoai())? (dsThueBao[j]->getLoai() < pivot->getLoai()): (tieuChi == 1 ? dsThueBao[j]->getSoDuoi() < pivot->getSoDuoi(): dsThueBao[j]->getTenDonVi() < pivot->getTenDonVi());
        if (thoaMan) {
            i++;
            ThueBaoCoDinh* temp = dsThueBao[i];
            dsThueBao[i] = dsThueBao[j];
            dsThueBao[j] = temp;
        }
    }
    ThueBaoCoDinh* temp = dsThueBao[i + 1];
    dsThueBao[i + 1] = dsThueBao[high];
    dsThueBao[high] = temp;
    return i + 1;
}

void ThanhPho::quickSort(int low, int high, int tieuChi)
{
    if (low < high) {
        int pi = partition(low, high, tieuChi);
        quickSort(low, pi - 1, tieuChi);
        quickSort(pi + 1, high, tieuChi);
    }
}

int ThanhPho::binarySearchTheoSDT(const string& soDuoi)
{
    if (dsThueBao.empty()) return -1;
    int ranhGioi = 0;
    while (ranhGioi < dsThueBao.size() && dsThueBao[ranhGioi]->getLoai() == 1) ranhGioi++;

    auto timNhiPhan = [&](int l, int r) {
        while (l <= r) {
            int m = l + (r - l) / 2;
            if (dsThueBao[m]->getSoDuoi() == soDuoi) return m;
            if (dsThueBao[m]->getSoDuoi() < soDuoi) l = m + 1;
            else r = m - 1;
        }
        return -1;
    };

    int kq = timNhiPhan(0, ranhGioi - 1);
    return (kq != -1) ? kq : timNhiPhan(ranhGioi, dsThueBao.size() - 1);
}

bool ThanhPho::kiemTraTonTai(const string& soDuoi)
{
    if (dsThueBao.empty()) return false;
    quickSort(0, dsThueBao.size() - 1, 1);
    return (binarySearchTheoSDT(soDuoi) != -1);
}

bool ThanhPho::themThueBao(ThueBaoCoDinh* tb)
{
    if (kiemTraTonTai(tb->getSoDuoi())) return false;
    dsThueBao.push_back(tb);
    return true;
}

bool ThanhPho::suaThueBao(int index, int loai, const string& ten, const string& dd, const string& dc, const string& sd)
{
    if (index < 0 || index >= dsThueBao.size()) return false;

    ThueBaoCoDinh* target = dsThueBao[index];
    if (sd != target->getSoDuoi() && kiemTraTonTai(sd)) {
        return false;
    }

    if (target->getLoai() == loai) {
        target->setTenDonVi(ten);
        target->setDinhDanh(dd);
        target->setDiaChi(dc);
        target->setSoDuoi(sd);
    } else {
        ThueBaoCoDinh* moi = (loai == 1)
            ? static_cast<ThueBaoCoDinh*>(new ThueBaoCaNhan(ten, dd, dc, sd))
            : static_cast<ThueBaoCoDinh*>(new ThueBaoDoanhNghiep(ten, dd, dc, sd));
        for (int i = 0; i < dsThueBao.size(); i++) {
            if (dsThueBao[i] == target) {
                delete target;
                dsThueBao[i] = moi;
                break;
            }
        }
    }
    return true;
}

bool ThanhPho::xoaThueBao(const string& soDuoi)
{
    quickSort(0, dsThueBao.size() - 1, 1);
    int idx = binarySearchTheoSDT(soDuoi);
    if (idx != -1) {
        delete dsThueBao[idx];
        dsThueBao.erase(idx);
        return true;
    }
    return false;
}

Vector<string> ThanhPho::xoaSoTrung()
{
    Vector<string> dsDaXoa;
    if (dsThueBao.size() < 2) return dsDaXoa;

    quickSort(0, dsThueBao.size() - 1, 1);
    for (int i = 0; i < dsThueBao.size() - 1; ) {
        if (dsThueBao[i]->getSoDuoi() == dsThueBao[i + 1]->getSoDuoi()) {
            dsDaXoa.push_back("(" + maVung + ") " + dsThueBao[i + 1]->getSoDuoi() + " - " + dsThueBao[i + 1]->getTenDonVi());
            delete dsThueBao[i + 1];
            dsThueBao.erase(i + 1);
        } else {
            i++;
        }
    }
    return dsDaXoa;
}

void ThanhPho::sapXepDanhBa(int tieuChi)
{
    if (!dsThueBao.empty()) quickSort(0, dsThueBao.size() - 1, tieuChi);
}

int ThanhPho::getSoCaNhan() const
{
    int dem = 0;
    for (int i = 0; i < dsThueBao.size(); i++) if (dsThueBao[i]->getLoai() == 1) dem++;
    
    return dem;
}

int ThanhPho::getSoDoanhNghiep() const
{
    int dem = 0;
    for (int i = 0; i < dsThueBao.size(); i++) if (dsThueBao[i]->getLoai() == 2) dem++;
    
    return dem;
}