#ifndef THANHPHO_H
#define THANHPHO_H

#include "ThueBaoCoDinh.h"
#include "Vector.h"
#include <string>

using namespace std;

class ThanhPho
{
private:
    string tenTinh;
    string maVung;
    Vector<ThueBaoCoDinh*> dsThueBao;

    void quickSort(int low, int high, int tieuChi);
    int partition(int low, int high, int tieuChi);
    int binarySearchTheoSDT(const string& soDuoi);

public:
    ThanhPho(const string& ten, const string& mv = "");
    ~ThanhPho();

    const string& getTenTinh() const { return tenTinh; }
    const string& getMaVung() const { return maVung; }
    int getTongThueBao() const { return dsThueBao.size(); }
    int getSoCaNhan() const;
    int getSoDoanhNghiep() const;
    Vector<ThueBaoCoDinh*>& getDanhSachThueBao() { return dsThueBao; }
    const Vector<ThueBaoCoDinh*>& getDanhSachThueBao() const { return dsThueBao; }

    void themThueBaoTuFile(ThueBaoCoDinh* tb);

    bool kiemTraTonTai(const string& soDuoi);
    bool themThueBao(ThueBaoCoDinh* tb);
    bool suaThueBao(int index, int loai, const string& ten, const string& dd, const string& dc, const string& sd);
    bool xoaThueBao(const string& soDuoi);
    Vector<string> xoaSoTrung();
    void sapXepDanhBa(int tieuChi);
};

#endif