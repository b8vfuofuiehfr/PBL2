#include "ThanhPho.h"
#include "Algorithm.h"

using std::string;

ThanhPho::~ThanhPho()
{
    for (int i = 0; i < dsThueBao.size(); i++) delete dsThueBao[i];
    dsThueBao.clear();
}

void ThanhPho::themThueBaoTuFile(ThueBaoCoDinh* tb)
{
    if (!tb) return;
    dsThueBao.push_back(tb);
    if (tb->getLoai() == 1) soCaNhan++;
    trangThaiSapXep = 0;
}

bool ThanhPho::nhoHon(const ThueBaoCoDinh* a, const ThueBaoCoDinh* b, int tieuChi)
{
    if (tieuChi == 0) {
        return (a->getSoDuoi() != b->getSoDuoi()) ? (a->getSoDuoi() < b->getSoDuoi()) : (a->getLoai() < b->getLoai());
    }
    if (a->getLoai() != b->getLoai()) return a->getLoai() < b->getLoai();
    return (tieuChi == 1) ? (a->getSoDuoi() < b->getSoDuoi()) : (a->getTenDonVi() < b->getTenDonVi());
}

int ThanhPho::binarySearchTheoSDT(const string& soDuoi) const
{
    auto soSanhSDT = [&](const ThueBaoCoDinh* tb) { return tb->getSoDuoi().compare(soDuoi); };
    int kq = binarySearch(dsThueBao, 0, soCaNhan - 1, soSanhSDT);
    return (kq != -1) ? kq : binarySearch(dsThueBao, soCaNhan, dsThueBao.size() - 1, soSanhSDT);
}

int ThanhPho::timViTriKhongSapXep(const string& soDuoi) const
{
    if (trangThaiSapXep == 1) return binarySearchTheoSDT(soDuoi);
    for (int i = 0; i < dsThueBao.size(); i++) {
        if (dsThueBao[i]->getSoDuoi() == soDuoi) return i;
    }
    return -1;
}

int ThanhPho::timViTriTheoSDT(const string& soDuoi)
{
    if (dsThueBao.empty()) return -1;
    if (trangThaiSapXep != 1) sapXepDanhBa(1);
    return binarySearchTheoSDT(soDuoi);
}

bool ThanhPho::themThueBao(ThueBaoCoDinh* tb)
{
    if (!tb || kiemTraTonTai(tb->getSoDuoi())) return false;
    themThueBaoTuFile(tb);
    return true;
}

bool ThanhPho::suaThueBao(int index, int loai, const string& ten, const string& dd, const string& dc, const string& sd)
{
    if (index < 0 || index >= dsThueBao.size()) return false;

    ThueBaoCoDinh* target = dsThueBao[index];
    bool doiSoDuoi = (sd != target->getSoDuoi());
    if (doiSoDuoi && kiemTraTonTai(sd)) return false;

    bool doiLoai = (target->getLoai() != loai);
    bool doiTen  = (ten != target->getTenDonVi());

    if (!doiLoai) {
        target->setTenDonVi(ten);
        target->setDinhDanh(dd);
        target->setDiaChi(dc);
        target->setSoDuoi(sd);
    } else {
        soCaNhan += (loai == 1 ? 1 : -1);
        delete target;
        dsThueBao[index] = (loai == 1)
            ? static_cast<ThueBaoCoDinh*>(new ThueBaoCaNhan(ten, dd, dc, sd))
            : static_cast<ThueBaoCoDinh*>(new ThueBaoDoanhNghiep(ten, dd, dc, sd));
    }

    if (doiLoai || (trangThaiSapXep == 1 && doiSoDuoi) || (trangThaiSapXep == 2 && doiTen))
        trangThaiSapXep = 0;
    return true;
}

bool ThanhPho::xoaThueBao(const string& soDuoi)
{
    int idx = timViTriKhongSapXep(soDuoi);
    if (idx == -1) return false;
    if (dsThueBao[idx]->getLoai() == 1) soCaNhan--;
    delete dsThueBao[idx];
    dsThueBao.erase(idx);
    return true;
}

int ThanhPho::xoaTheoChiSo(const Vector<int>& dsChiSo)
{
    int n = dsThueBao.size();
    if (n == 0 || dsChiSo.empty()) return 0;

    bool* danhDau = new bool[n]();
    for (int i = 0; i < dsChiSo.size(); i++) {
        if (dsChiSo[i] >= 0 && dsChiSo[i] < n) danhDau[dsChiSo[i]] = true;
    }

    int writeIdx = 0, soDaXoa = 0;
    for (int i = 0; i < n; i++) {
        if (danhDau[i]) {
            if (dsThueBao[i]->getLoai() == 1) soCaNhan--;
            delete dsThueBao[i];
            soDaXoa++;
        } else {
            dsThueBao[writeIdx++] = dsThueBao[i];
        }
    }

    delete[] danhDau;
    dsThueBao.truncate(writeIdx);
    return soDaXoa;
}

Vector<string> ThanhPho::xoaSoTrung()
{
    Vector<string> dsDaXoa;
    int n = dsThueBao.size();
    if (n < 2) return dsDaXoa;

    quickSort(dsThueBao, [](const ThueBaoCoDinh* a, const ThueBaoCoDinh* b) { return nhoHon(a, b, 0); });
    int writeIdx = 1;
    for (int i = 1; i < n; i++) {
        if (dsThueBao[i]->getSoDuoi() == dsThueBao[writeIdx - 1]->getSoDuoi()) {
            dsDaXoa.push_back("(" + maVung + ") " + dsThueBao[i]->getSoDuoi() + " - " + dsThueBao[i]->getTenDonVi());
            if (dsThueBao[i]->getLoai() == 1) soCaNhan--;
            delete dsThueBao[i];
        } else {
            dsThueBao[writeIdx++] = dsThueBao[i];
        }
    }
    dsThueBao.truncate(writeIdx);

    quickSort(dsThueBao, [](const ThueBaoCoDinh* a, const ThueBaoCoDinh* b) { return nhoHon(a, b, 1); });
    trangThaiSapXep = 1;
    return dsDaXoa;
}

void ThanhPho::sapXepDanhBa(int tieuChi)
{
    if (tieuChi != 1 && tieuChi != 2) return;
    if (trangThaiSapXep != tieuChi) {
        quickSort(dsThueBao, [tieuChi](const ThueBaoCoDinh* a, const ThueBaoCoDinh* b) { return nhoHon(a, b, tieuChi); });
    }
    trangThaiSapXep = tieuChi;
}