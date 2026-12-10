#pragma once

#include <string>
#include <vector>

class Canh
{
private:
    int den;
    double m;
    int ten;
    double phat;
public:
    Canh (int den = 0, double m = 0, int ten = 0, double phat = 1.0);
    
    int getDen() const;
    double getM() const;
    int getTen() const;
    double getPhat() const;

    void setPhat(double phat);
};

class DoThi
{
private:
    vecto<double> nx, ny;
    vecto<vecto<Canh> ke, nguoc;
    vecto<string> tenDuong; 
    vecto<char> dungDuoc;
    vecto<int> nutDiem;
    bool dungDuong;

    void ThemCanh(int u, int v, double m, int ten);
    vecto<char> DuyetTu(const vecto<vecto<Canh>>& dsKe, int s) const;
    int DinhGanNhat(double x, double y, bool chiDungDuoc) const;
    void TimMangChinh();
public:
    DoThi();

    void ToaDoAnh(double vido, double kinhdo, double& x, double& y) const;
    double DoDai(int u, int v) const;
    bool DocDuongPho(const char* tenFile);
    bool coDuong() const;
    int getNutDiem(int i) const;

    const vecto<double>& getNx() const;
    const vecto<double>& getNy() const;

    const vecto<vecto<Canh>>& getKe() const;
    const vecto<vecto<Canh>>& getNguoc() const;

    const vector<string>& getTenDuong() const;
    const vector<char>& getDungDuoc() const;
};
