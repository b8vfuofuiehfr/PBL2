#ifndef QUANLYDANHBA_H
#define QUANLYDANHBA_H

#include "ThanhPho.h"
#include "Vector.h"
#include <string>

using namespace std;

class QuanLyDanhBa
{
private:
    Vector<ThanhPho*> dsThanhPho;
    QuanLyDanhBa();
    ~QuanLyDanhBa();

public:
    QuanLyDanhBa(const QuanLyDanhBa&) = delete;
    QuanLyDanhBa& operator=(const QuanLyDanhBa&) = delete;

    static QuanLyDanhBa& getInstance() {
        static QuanLyDanhBa instance;
        return instance;
    }

    const Vector<ThanhPho*>& getDanhSachThanhPho() const { return dsThanhPho; }
    ThanhPho* timThanhPho(const string& tenTinh);
    ThanhPho* timThanhPhoTheoMaVung(const string& maVung);

    bool themTinh(const string& tenTinh, const string& maVung);
    void xoaTinh(const string& tenTinh);

    void docFile();
    void ghiFile();
};

#endif