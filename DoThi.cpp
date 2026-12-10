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

void Canh::setPhat(double Phat)
{
    this->phat = phat;
}

DoThi::DoThi()
{
    coDuong = false;
}

void DoThi::ToaDoAnh(double vido, double kinhdo, double& x, double& y) const
{
    double r = vido * PI/180;

    x = (kinhdo +180)/360 * CO - GOC_X;

    y = (1-log(tan(r) + 1 / cos(r))/PI)/2 * CO - GOC_Y;
}

double DoDai(int u, int v) const
{
    double dx = nx[u] - nx[v];
    double dy = ny[u] - ny[v];

    return sqrt(dx * dx + dy * dy) * MET_1_DIEM;
}

void DoThi::ThemCanh(int u, int v, double m, int ten)
{
    ke[u].push_back(Canh(v, m, ten, 1.0));
    nguoc[v].push_back(Canh(u, m, ten, 1.0));
}

vecto<char> DoThi::DuyetTu(const vector<vector<Canh>>& dsKe, int s) const
{
    vecto<char> tham(dsKe.size(), 0);
    vecto<int> nganXep(1,s);
    tham[s] = 1;
    while(!nganXep.empty())
    {
        int u = nganXep.back();
        nganXep.pop_back();
        for(const Canh& e : dsKe[u])
        {
            int v = e.getDen();
            if(!tham[v])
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

    for(int i = 0; i < (int)nx.size(); i++)
    {
        if(chiDungDuoc && !dungDuoc[i])
            continue;

        double d = (nx[i] - x) * (nx[i] - x) + (ny[i] - y) * (ny[i] - y);
        
        if(d < tot)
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

    for(int i = 0; i < N; i++)
    {
        int s = DinhGanNhat(X[i], Y[i], false);

        if(s == -1)
            continue;

            vecto<char> di = DuyetTu(ke, s);
            vector<char> ve = DuyetTu(nguoc, s);

            int dem = 0;

            for(size_t k = 0; k < di.size(); k++)
            {
                di[k] = di[k] && ve[k];
                dem += di[k];
            }

            if(dem > lonNhat)
            {
                lonNhat = dem;
                dungDuoc = di;
            }
    }
    nutDiem.resize(n, -1);

    for(int i = 0; i < N; i++)
    {
        nutDiem[i] = DinhGanNhat(X[i], Y[i], true);
    }
}