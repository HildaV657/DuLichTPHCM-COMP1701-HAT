// LỘ TRÌNH: xử lý lựa chọn của người dùng, tìm thứ tự tham quan, so sánh các đường
#pragma once
#include <string>
#include <vector>
#include "Dijkstra.h"
#include "DoThi.h"
#include "DuLieu.h"
#include "KetQua.h"
using namespace std;

class LoTrinh
{
private:
    DoThi& doThi;
    Dijkstra dijkstra;
    KetQua ketQua;

    bool chon[N];               // điểm người dùng đã chọn
    int batDau;                 // điểm xuất phát
    vector<Duong> veDuong;      // các đường sẽ được vẽ

    // dùng cho quay lui
    double D[N][N];             // D[a][b] = đường ngắn nhất từ địa điểm a đến b (mét)
    int soDiem;
    int thuTu[N], totNhat[N];
    bool daDi[N];
    double mTotNhat;

    void Thu(int k, int u, double m);
    wstring SoSanhCacDuong(int a, int b);
    wstring NhieuDiem(const vector<int>& dsChon);

public:
    LoTrinh(DoThi& doThi);

    bool TimDuong(wstring& kq);          // false nếu có lỗi (kq là thông báo)
    void DoiChon(int i);                 // chọn / bỏ chọn điểm i
    void setBatDau(int i);
    void XoaChon();

    bool daChon(int i) const;
    int getBatDau() const;
    const vector<Duong>& getVeDuong() const;
};