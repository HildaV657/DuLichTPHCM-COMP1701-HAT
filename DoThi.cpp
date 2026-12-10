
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
    coDuong = false;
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
        int s = DinhGanNhat(X[i], Y[i], false);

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
        nutDiem[i] = DinhGanNhat(X[i], Y[i], true);
    }

    coDuong = (lonNhat > 0);
}

bool DoThi::coDuong() const
{
    return coDuong;
}

int DoThi::getNutDiem(int i) const
{
    if (i < 0 || i >= (int)nutDiem.size())
    {
        return -1;
    }

    return nutDiem[i];
}

const vector<double>& DoThi::getNx() const
{
    return nx;
}

const vector<double>& DoThi::getNy() const
{
    return ny;
}

const vector<vector<Canh>>& DoThi::getKe() const
{
    return ke;
}

const vector<vector<Canh>>& DoThi::getNguoc() const
{
    return nguoc;
}

const vector<string>& DoThi::getTenDuong() const
{
    return tenDuong;
}

const vector<char>& DoThi::getDungDuoc() const
{
    return dungDuoc;
}
