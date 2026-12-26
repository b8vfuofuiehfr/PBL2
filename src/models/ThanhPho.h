#ifndef THANHPHO_H
#define THANHPHO_H

#include "ThueBaoCoDinh.h"
#include "Vector.h"
#include <string>

class ThanhPho
{
private:
    std::string tenTinh;
    std::string maVung;
    Vector<ThueBaoCoDinh*> dsThueBao;
    int soCaNhan;
    int trangThaiSapXep; // 0: chua sap xep, 1: theo (loai, soDuoi), 2: theo (loai, ten)

    static bool nhoHon(const ThueBaoCoDinh* a, const ThueBaoCoDinh* b, int tieuChi);
    int binarySearchTheoSDT(const std::string& soDuoi) const;

public:
    ThanhPho(const std::string& ten, const std::string& mv = "")
        : tenTinh(ten), maVung(mv), soCaNhan(0), trangThaiSapXep(0) {}
    ~ThanhPho();

    ThanhPho(const ThanhPho&) = delete;
    ThanhPho& operator=(const ThanhPho&) = delete;

    const std::string& getTenTinh() const { return tenTinh; }
    const std::string& getMaVung() const { return maVung; }
    int getTongThueBao() const { return dsThueBao.size(); }
    int getSoCaNhan() const { return soCaNhan; }
    int getSoDoanhNghiep() const { return dsThueBao.size() - soCaNhan; }
    int getTrangThaiSapXep() const { return trangThaiSapXep; }
    const Vector<ThueBaoCoDinh*>& getDanhSachThueBao() const { return dsThueBao; }

    void themThueBaoTuFile(ThueBaoCoDinh* tb);
    int timViTriKhongSapXep(const std::string& soDuoi) const;
    int timViTriTheoSDT(const std::string& soDuoi);
    bool kiemTraTonTai(const std::string& soDuoi) const { return timViTriKhongSapXep(soDuoi) != -1; }

    bool themThueBao(ThueBaoCoDinh* tb);
    bool suaThueBao(int index, int loai, const std::string& ten, const std::string& dd, const std::string& dc, const std::string& sd);
    bool xoaThueBao(const std::string& soDuoi);
    int xoaTheoChiSo(const Vector<int>& dsChiSo);
    Vector<std::string> xoaSoTrung();
    void sapXepDanhBa(int tieuChi);
};

#endif