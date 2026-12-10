#include "Dijkstra.h"
#include <algorithm>
#include <queue>
#include <set>
#include <utility>
#include "DoThi.h"
#include "DuLieu.h"

void XoaPhat() {
    for (auto& ds : ke) for (Canh& e : ds) e.phat = 1;
}

// Dijkstra từ s đến t. Dùng hàng đợi ưu tiên vì có hàng chục nghìn đỉnh (nhanh hơn tìm đỉnh bằng vòng for).
// Cạnh có hệ số phạt > 1 bị coi là "dài hơn" -> thuật toán sẽ tránh nó.
Duong Dijkstra(int s, int t) {
    vector<double> d(nx.size(), VOCUC);
    vector<int> truoc(nx.size(), -1);
    typedef std::pair<double, int> P;
    std::priority_queue<P, vector<P>, std::greater<P>> hang;
    d[s] = 0;
    hang.push({0, s});
    while (!hang.empty()) {
        P x = hang.top();
        hang.pop();
        int u = x.second;
        if (x.first > d[u]) continue;            // bản ghi cũ, bỏ qua
        if (u == t) break;
        for (const Canh& e : ke[u]) {
            double w = e.m * e.phat;
            if (d[u] + w < d[e.den]) {
                d[e.den] = d[u] + w;
                truoc[e.den] = u;
                hang.push({d[e.den], e.den});
            }
        }
    }
    Duong kq;
    if (d[t] >= VOCUC) return kq;                // không có đường đi
    for (int v = t; v != -1; v = truoc[v]) kq.dinh.push_back(v);
    std::reverse(kq.dinh.begin(), kq.dinh.end());
    kq.m = 0;
    for (size_t i = 0; i + 1 < kq.dinh.size(); i++) kq.m += DoDai(kq.dinh[i], kq.dinh[i + 1]);   // độ dài thật, không tính phạt
    return kq;
}

// Phần trăm (0..1) độ dài của đường a trùng với đường b
double TiLeTrung(const Duong& a, const Duong& b) {
    if (a.m <= 0) return 1;
    std::set<std::pair<int, int>> canhCuaB;
    for (size_t i = 0; i + 1 < b.dinh.size(); i++)
        canhCuaB.insert({std::min(b.dinh[i], b.dinh[i + 1]), std::max(b.dinh[i], b.dinh[i + 1])});
    double trung = 0;
    for (size_t i = 0; i + 1 < a.dinh.size(); i++) {
        int u = a.dinh[i], v = a.dinh[i + 1];
        if (canhCuaB.count({std::min(u, v), std::max(u, v)})) trung += DoDai(u, v);
    }
    return trung / a.m;
}

// Tìm tối đa 3 đường KHÁC NHAU từ s đến t:
// tìm đường ngắn nhất -> phạt các đoạn vừa đi (nhân 1,5 lần) -> tìm lại -> ...
// Chỉ nhận đường mới nếu không quá dài (<= 1,5 lần đường ngắn nhất) và không quá giống đường đã có (<= 80% trùng).
// Đây là cách gợi ý đường thay thế, không phải thuật toán k đường ngắn nhất chính xác.
vector<Duong> CacDuong(int s, int t) {
    vector<Duong> ds;
    XoaPhat();
    for (int lan = 0; lan < 15 && ds.size() < 3; lan++) {
        Duong p = Dijkstra(s, t);
        if (p.dinh.empty()) break;
        bool nhan = true;
        if (!ds.empty() && p.m > ds[0].m * 1.5) nhan = false;
        for (const Duong& c : ds) if (TiLeTrung(p, c) > 0.8) nhan = false;
        if (nhan) ds.push_back(p);
        for (size_t i = 0; i + 1 < p.dinh.size(); i++)
            for (Canh& e : ke[p.dinh[i]])
                if (e.den == p.dinh[i + 1]) e.phat *= 1.5;
    }
    XoaPhat();
    std::sort(ds.begin(), ds.end(), [](const Duong& a, const Duong& b) { return a.m < b.m; });
    return ds;
}
