#include "KetQua.h"
#include <cmath>
#include <utility>
#include "DuLieu.h"
#include "TienIch.h"
using namespace std;

KetQua::KetQua(const DoThi& doThi) : doThi(doThi) {}

int KetQua::TenCanh(int u, int v) const {
    for (const Canh& e : doThi.getKe(u)) if (e.getDen() == v) return e.getTen();
    return -1;
}

wstring KetQua::ChiDan(const vector<int>& p, int& soDoan) const {
    vector<pair<int, double>> doan;             // (tên đường, độ dài) các đoạn liên tiếp cùng tên
    for (size_t i = 0; i + 1 < p.size(); i++) {
        int ten = TenCanh(p[i], p[i + 1]);
        double m = doThi.DoDai(p[i], p[i + 1]);
        if (!doan.empty() && doan.back().first == ten) doan.back().second += m;
        else doan.push_back({ten, m});
    }
    vector<pair<int, double>> gon;              // gộp đoạn ngắn (< 40 m) vào đoạn trước
    for (auto& d : doan) {
        if (!gon.empty() && (d.second < 40 || gon.back().first == d.first)) gon.back().second += d.second;
        else gon.push_back(d);
    }
    soDoan = (int)gon.size();
    wstring s;
    for (auto& d : gon)
        s += L"   - " + TienIch::Rong(doThi.getTenDuong(d.first)) + L" (" + TienIch::Met(d.second) + L")\r\n";
    return s;
}

double KetQua::ChimBay(int a, int b) const {
    double dx = DIADIEM[a].getX() - DIADIEM[b].getX();
    double dy = DIADIEM[a].getY() - DIADIEM[b].getY();
    return sqrt(dx * dx + dy * dy) * MET_1_DIEM;
}