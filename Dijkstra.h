// THUẬT TOÁN: Dijkstra và tìm các đường đi thay thế
#pragma once
#include <vector>
#include "DoThi.h"
#include "DuLieu.h"
using namespace std;

class Duong
{
private:
    vector<int> dinh;   // các đỉnh đi qua, từ đầu đến cuối
    double m;           // độ dài thật (mét), VOCUC = chưa có đường

public:
    Duong();

    const vector<int>& getDinh() const;
    double getM() const;
    bool Rong() const;

    void setDinh(const vector<int>& dinh);
    void setM(double m);
    void Noi(const Duong& khac);   // nối thêm các đỉnh của đường khác
};

class Dijkstra
{
private:
    DoThi& doThi;

public:
    Dijkstra(DoThi& doThi);

    Duong TimDuong(int s, int t) const;                     // đường ngắn nhất từ s đến t
    double TiLeTrung(const Duong& a, const Duong& b) const; // phần (0..1) của a trùng với b
    vector<Duong> CacDuong(int s, int t);                   // tối đa 3 đường khác nhau
};