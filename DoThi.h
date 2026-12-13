#pragma once
#include <string>
#include <vector>
using namespace std;

class Canh
{
private:
    int den;        // đỉnh đến
    double m;       // độ dài (mét)
    int ten;        // chỉ số trong danh sách tên đường
    double phat;    // hệ số phạt khi tìm đường thay thế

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
    vector<double> nx, ny;              // tọa độ đỉnh trên ảnh bản đồ
    vector<vector<Canh>> ke, nguoc;     // danh sách kề và danh sách kề ngược
    vector<string> tenDuong;
    vector<char> dungDuoc;              // 1 = đỉnh thuộc mạng đường chính
    vector<int> nutDiem;                // đỉnh gần nhất của từng địa điểm
    bool daCoDuong;                     // đã đọc được dữ liệu đường hay chưa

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

    void XoaPhat();                         // đặt lại mọi hệ số phạt về 1
    void PhatCanh(int u, int v, double he); // nhân hệ số phạt cho cạnh u -> v

    int getSoDinh() const;
    int getNutDiem(int i) const;
    double getX(int u) const;
    double getY(int u) const;
    const vector<Canh>& getKe(int u) const;
    string getTenDuong(int i) const;
};