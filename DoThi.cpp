#include "DoThi.h"

#include <cmath>
#include <cstdlib>
#include <fstream>
#include <map>
#include <unordered_map>
#include <utility>

#include "DuLieu.h"
#include "TienIch.h"

using namespace std;

Canh::Canh(int den, double m, int ten, double phat)
{
    this->den = den;
    this->m = m;
    this->ten = ten;
    this->phat = phat;
}

int Canh::getDen() const
{
    return den;
}

double Canh::getM() const
{
    return m;
}

int Canh::getTen() const
{
    return ten;
}

double Canh::getPhat() const
{
    return phat;
}

void Canh::setPhat(double phat)
{
    this->phat = phat;
}


DoThi::DoThi()
{
    daCoDuong = false;
}

void DoThi::ToaDoAnh(double vido, double kinhdo, double& x, double& y) const
{
    double r = vido * PI / 180.0;

    x = (kinhdo + 180.0) / 360.0 * CO - GOC_X;

    y = (1.0 - log(tan(r) + 1.0 / cos(r)) / PI) / 2.0 * CO - GOC_Y;
}

double DoThi::DoDai(int u, int v) const
{
    if (u < 0 || v < 0 ||
        u >= (int)nx.size() || v >= (int)nx.size() ||
        u >= (int)ny.size() || v >= (int)ny.size())
    {
        return VOCUC;
    }

    double dx = nx[u] - nx[v];
    double dy = ny[u] - ny[v];

    return sqrt(dx * dx + dy * dy) * MET_1_DIEM;
}

void DoThi::ThemCanh(int u, int v, double m, int ten)
{
    if (u < 0 || v < 0 ||
        u >= (int)ke.size() || v >= (int)nguoc.size())
    {
        return;
    }

    ke[u].push_back(Canh(v, m, ten, 1.0));
    nguoc[v].push_back(Canh(u, m, ten, 1.0));
}

vector<char> DoThi::DuyetTu(
    const vector<vector<Canh>>& dsKe, int s) const
{
    vector<char> tham(dsKe.size(), 0);

    if (s < 0 || s >= (int)dsKe.size())
    {
        return tham;
    }

    vector<int> nganXep;
    nganXep.push_back(s);

    tham[s] = 1;

    while (!nganXep.empty())
    {
        int u = nganXep.back();
        nganXep.pop_back();

        for (const Canh& e : dsKe[u])
        {
            int v = e.getDen();

            if (v < 0 || v >= (int)dsKe.size())
            {
                continue;
            }

            if (!tham[v])
            {
                tham[v] = 1;
                nganXep.push_back(v);
            }
        }
    }

    return tham;
}

int DoThi::DinhGanNhat(double x, double y, bool chiDungDuoc) const
{
    int kq = -1;
    double tot = VOCUC;

    int soDinh = (int)nx.size();

    if ((int)ny.size() < soDinh)
    {
        soDinh = (int)ny.size();
    }

    for (int i = 0; i < soDinh; i++)
    {
        if (chiDungDuoc)
        {
            if (i >= (int)dungDuoc.size() || !dungDuoc[i])
            {
                continue;
            }
        }

        double dx = nx[i] - x;
        double dy = ny[i] - y;

        double d = dx * dx + dy * dy;

        if (d < tot)
        {
            tot = d;
            kq = i;
        }
    }

    return kq;
}

void DoThi::TimMangChinh()
{
    dungDuoc.assign(nx.size(), 0);

    int lonNhat = 0;

    for (int i = 0; i < N; i++)
    {
        int s = DinhGanNhat(DIADIEM[i].getX(), DIADIEM[i].getY(), false);

        if (s == -1)
        {
            continue;
        }

        vector<char> di = DuyetTu(ke, s);
        vector<char> ve = DuyetTu(nguoc, s);

        int dem = 0;

        for (size_t k = 0; k < di.size() && k < ve.size(); k++)
        {
            di[k] = di[k] && ve[k];

            if (di[k])
            {
                dem++;
            }
        }

        if (dem > lonNhat)
        {
            lonNhat = dem;
            dungDuoc = di;
        }
    }

    nutDiem.resize(N, -1);

    for (int i = 0; i < N; i++)
    {
        nutDiem[i] = DinhGanNhat(DIADIEM[i].getX(), DIADIEM[i].getY(), true);
    }

    daCoDuong = (lonNhat > 0);
}

// Đọc file .osm: <node> là đỉnh, <way> là con đường (dãy các đỉnh)
bool DoThi::DocDuongPho(const char* tenFile)
{
    ifstream f(tenFile);
    if (!f)
    {
        return false;
    }

    nx.clear();
    ny.clear();
    ke.clear();
    nguoc.clear();
    tenDuong.clear();
    daCoDuong = false;

    unordered_map<string, int> chiSoNut;   // id trong file -> số thứ tự đỉnh
    map<string, int> chiSoTen;             // tên đường -> chỉ số trong tenDuong
    vector<int> nutCuaDuong;
    string dong, ten, motChieu, vongXuyen;
    bool trongDuong = false;

    while (getline(f, dong))
    {
        if (dong.find("<node ") != string::npos)
        {
            string id = TienIch::DocThuocTinh(dong, "id");
            string vido = TienIch::DocThuocTinh(dong, "lat");
            string kinhdo = TienIch::DocThuocTinh(dong, "lon");
            if (id.empty() || vido.empty() || kinhdo.empty())
            {
                continue;
            }

            double x, y;
            ToaDoAnh(atof(vido.c_str()), atof(kinhdo.c_str()), x, y);
            chiSoNut[id] = (int)nx.size();
            nx.push_back(x);
            ny.push_back(y);
            ke.push_back(vector<Canh>());
            nguoc.push_back(vector<Canh>());
        }
        else if (dong.find("<way ") != string::npos)
        {
            trongDuong = true;
            nutCuaDuong.clear();
            ten.clear();
            motChieu.clear();
            vongXuyen.clear();
        }
        else if (trongDuong && dong.find("<nd ") != string::npos)
        {
            auto it = chiSoNut.find(TienIch::DocThuocTinh(dong, "ref"));
            if (it != chiSoNut.end())
            {
                nutCuaDuong.push_back(it->second);
            }
        }
        else if (trongDuong && dong.find("<tag ") != string::npos)
        {
            string k = TienIch::DocThuocTinh(dong, "k");
            string v = TienIch::DocThuocTinh(dong, "v");
            if (k == "name") ten = v;
            if (k == "oneway") motChieu = v;
            if (k == "junction") vongXuyen = v;
        }
        else if (trongDuong && dong.find("</way>") != string::npos)
        {
            trongDuong = false;
            if (ten.empty())
            {
                ten = "Đường không tên";
            }

            if (!chiSoTen.count(ten))
            {
                chiSoTen[ten] = (int)tenDuong.size();
                tenDuong.push_back(ten);
            }
            int maTen = chiSoTen[ten];

            // oneway=-1: chỉ đi ngược chiều vẽ; vòng xuyến mặc định là một chiều
            bool nguocChieu = (motChieu == "-1");
            bool chiXuoi = (motChieu == "yes" || motChieu == "1" ||
                            (vongXuyen == "roundabout" && motChieu != "no"));

            for (size_t i = 0; i + 1 < nutCuaDuong.size(); i++)
            {
                int u = nutCuaDuong[i];
                int v = nutCuaDuong[i + 1];
                double m = DoDai(u, v);

                if (!nguocChieu) ThemCanh(u, v, m, maTen);
                if (!chiXuoi) ThemCanh(v, u, m, maTen);
            }
        }
    }

    TimMangChinh();
    return daCoDuong;
}

bool DoThi::coDuong() const
{
    return daCoDuong;
}

void DoThi::XoaPhat()
{
    for (auto& ds : ke)
    {
        for (Canh& e : ds)
        {
            e.setPhat(1.0);
        }
    }
}

void DoThi::PhatCanh(int u, int v, double he)
{
    if (u < 0 || u >= (int)ke.size())
    {
        return;
    }

    for (Canh& e : ke[u])
    {
        if (e.getDen() == v)
        {
            e.setPhat(e.getPhat() * he);
        }
    }
}

int DoThi::getSoDinh() const
{
    return (int)nx.size();
}

int DoThi::getNutDiem(int i) const
{
    if (i < 0 || i >= (int)nutDiem.size())
    {
        return -1;
    }
    return nutDiem[i];
}

double DoThi::getX(int u) const
{
    return nx[u];
}

double DoThi::getY(int u) const
{
    return ny[u];
}

const vector<Canh>& DoThi::getKe(int u) const
{
    return ke[u];
}

string DoThi::getTenDuong(int i) const
{
    if (i < 0 || i >= (int)tenDuong.size())
    {
        return "";
    }
    return tenDuong[i];
}