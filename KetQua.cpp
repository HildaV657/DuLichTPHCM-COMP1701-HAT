#include "KetQua.h"
#include <cmath>
#include <utility>
#include "DoThi.h"
#include "DuLieu.h"
#include "TienIch.h"

int TenCanh(int u, int v) {
    for (const Canh& e : ke[u]) if (e.den == v) return e.ten;
    return 0;
}

// Liệt kê "đi bao xa trên đường nào". soDoan = số đoạn (đổi đường = soDoan - 1)
wstring ChiDan(const vector<int>& p, int& soDoan) {
    vector<std::pair<int, double>> doan;             // (tên đường, độ dài) các đoạn liên tiếp cùng tên
    for (size_t i = 0; i + 1 < p.size(); i++) {
        int ten = TenCanh(p[i], p[i + 1]);
        double m = DoDai(p[i], p[i + 1]);
        if (!doan.empty() && doan.back().first == ten) doan.back().second += m;
        else doan.push_back({ten, m});
    }
    vector<std::pair<int, double>> gon;              // gộp đoạn ngắn (< 40 m) vào đoạn trước cho đỡ rối
    for (auto& d : doan) {
        if (!gon.empty() && (d.second < 40 || gon.back().first == d.first)) gon.back().second += d.second;
        else gon.push_back(d);
    }
    soDoan = (int)gon.size();
    wstring s;
    for (auto& d : gon) s += L"   - " + Rong(tenDuong[d.first]) + L" (" + Met(d.second) + L")\r\n";
    return s;
}

double ChimBay(int a, int b) {           // khoảng cách đường thẳng giữa 2 địa điểm (cách làm của bản cũ)
    double dx = X[a] - X[b], dy = Y[a] - Y[b];
    return std::sqrt(dx * dx + dy * dy) * MET_1_DIEM;
}
