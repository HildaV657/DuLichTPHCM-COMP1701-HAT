
#pragma once

#include <string>
#include <vector>

using namespace std;

class Canh
{
private:
    int den;
    double m;
    int ten;
    double phat;

public:
    Canh(int den = 0, double m = 0, int ten = 0, double phat = 1.0);

    int getDen() const;
    double getM() const;
    int getTen() const;
    double getPhat() const;

    void setPhat(double phat);
};

class DoThi
{
private:
    vector<double> nx, ny;
    vector<vector<Canh>> ke, nguoc;
    vector<string> tenDuong;
    vector<char> dungDuoc;
    vector<int> nutDiem;
    bool coDuong;

    void ThemCanh(int u, int v, double m, int ten);
    vector<char> DuyetTu(const vector<vector<Canh>>& dsKe, int s) const;
    int DinhGanNhat(double x, double y, bool chiDungDuoc) const;
    void TimMangChinh();

public:
    DoThi();

    void ToaDoAnh(double vido, double kinhdo, double& x, double& y) const;
    double DoDai(int u, int v) const;
    bool DocDuongPho(const char* tenFile);
    bool coDuong() const;

    int getNutDiem(int i) const;

    const vector<double>& getNx() const;
    const vector<double>& getNy() const;

    const vector<vector<Canh>>& getKe() const;
    const vector<vector<Canh>>& getNguoc() const;

    const vector<string>& getTenDuong() const;
    const vector<char>& getDungDuoc() const;
};
