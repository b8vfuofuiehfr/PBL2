#include "ThueBaoCoDinh.h"

using std::string;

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

string ThueBaoCoDinh::taochuoi() const
{
    const string& dd = getDinhDanh();
    string kq;
    kq.reserve(5 + tenDonVi.size() + dd.size() + diaChi.size() + soDuoi.size());
    kq += (getLoai() == 1 ? '1' : '2');
    kq += '|'; kq += tenDonVi;
    kq += '|'; kq += dd;
    kq += '|'; kq += diaChi;
    kq += '|'; kq += soDuoi;
    return kq;
}

ThueBaoCoDinh* ThueBaoCoDinh::chinhsuadata(const string& line)
{
    size_t pos = 0;
    string flag = tachTruong(line, pos);
    string ten  = tachTruong(line, pos);
    string dd   = tachTruong(line, pos);
    string dc   = tachTruong(line, pos);
    string sd   = tachTruong(line, pos);

    if (flag == "1") return new ThueBaoCaNhan(ten, dd, dc, sd);
    if (flag == "2") return new ThueBaoDoanhNghiep(ten, dd, dc, sd);
    return nullptr;
}