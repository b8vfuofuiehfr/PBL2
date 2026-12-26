#ifndef QUANLYDANHBA_H
#define QUANLYDANHBA_H

#include "ThanhPho.h"
#include "Vector.h"
#include <string>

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
    ThanhPho* timThanhPho(const std::string& tenTinh);
    ThanhPho* timThanhPhoTheoMaVung(const std::string& maVung);

    bool themTinh(const std::string& tenTinh, const std::string& maVung);
    void xoaTinh(const std::string& tenTinh);

    void docFile();
    void ghiFile();
    void ghiFileTinh();
    void ghiFileDanhBa();
};

#endif