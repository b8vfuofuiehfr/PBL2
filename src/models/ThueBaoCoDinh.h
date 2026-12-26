#ifndef THUEBAOCODINH_H
#define THUEBAOCODINH_H

#include <string>

// ================= LOP TRU TUONG (ABSTRACT CLASS) =================
class ThueBaoCoDinh
{
protected:
    std::string tenDonVi;
    std::string diaChi;
    std::string soDuoi;

public:
    ThueBaoCoDinh(const std::string& ten, const std::string& dc, const std::string& sd)
        : tenDonVi(ten), diaChi(dc), soDuoi(sd) {}
    virtual ~ThueBaoCoDinh() = default;

    virtual int getLoai() const = 0;
    virtual const std::string& getDinhDanh() const = 0;
    virtual void setDinhDanh(const std::string& dd) = 0;

    std::string taochuoi() const;
    const std::string& getTenDonVi() const { return tenDonVi; }
    const std::string& getDiaChi() const { return diaChi; }
    const std::string& getSoDuoi() const { return soDuoi; }
    void setTenDonVi(const std::string& ten) { tenDonVi = ten; }
    void setDiaChi(const std::string& dc) { diaChi = dc; }
    void setSoDuoi(const std::string& sd) { soDuoi = sd; }

    static ThueBaoCoDinh* chinhsuadata(const std::string& line);
};

class ThueBaoCaNhan : public ThueBaoCoDinh
{
private:
    std::string cccd;

public:
    ThueBaoCaNhan(const std::string& ten, const std::string& cc, const std::string& dc, const std::string& sd)
        : ThueBaoCoDinh(ten, dc, sd), cccd(cc) {}
    int getLoai() const override { return 1; }
    const std::string& getDinhDanh() const override { return cccd; }
    void setDinhDanh(const std::string& dd) override { cccd = dd; }
};

class ThueBaoDoanhNghiep : public ThueBaoCoDinh
{
private:
    std::string maSoThue;

public:
    ThueBaoDoanhNghiep(const std::string& ten, const std::string& mst, const std::string& dc, const std::string& sd)
        : ThueBaoCoDinh(ten, dc, sd), maSoThue(mst) {}
    int getLoai() const override { return 2; }
    const std::string& getDinhDanh() const override { return maSoThue; }
    void setDinhDanh(const std::string& dd) override { maSoThue = dd; }
};

#endif