#include "Dijkstra.h"
#include <algorithm>
#include <functional>
#include <queue>
#include <set>
#include <utility>
using namespace std;

Duong::Duong() : m(VOCUC) {}
const vector<int>& Duong::getDinh() const { return dinh; }
double Duong::getM() const { return m; }
bool Duong::Rong() const { return dinh.empty(); }
void Duong::setDinh(const vector<int>& dinh) { this->dinh = dinh; }
void Duong::setM(double m) { this->m = m; }
void Duong::Noi(const Duong& khac) { dinh.insert(dinh.end(), khac.dinh.begin(), khac.dinh.end()); }

Dijkstra::Dijkstra(DoThi& doThi) : doThi(doThi) {}

// Dùng hàng đợi ưu tiên. Cạnh có hệ số phạt > 1 bị coi là "dài hơn" nên sẽ bị tránh.
Duong Dijkstra::TimDuong(int s, int t) const {
    Duong kq;
    int n = doThi.getSoDinh();
    if (s < 0 || t < 0 || s >= n || t >= n) return kq;   // đỉnh không hợp lệ

    vector<double> d(n, VOCUC);
    vector<int> truoc(n, -1);
    typedef pair<double, int> P;
    priority_queue<P, vector<P>, greater<P>> hang;
    d[s] = 0;
    hang.push({0, s});
    while (!hang.empty()) {
        P x = hang.top();
        hang.pop();
        int u = x.second;
        if (x.first > d[u]) continue;            // bản ghi cũ, bỏ qua
        if (u == t) break;
        for (const Canh& e : doThi.getKe(u)) {
            int v = e.getDen();
            double w = e.getM() * e.getPhat();
            if (d[u] + w < d[v]) {
                d[v] = d[u] + w;
                truoc[v] = u;
                hang.push({d[v], v});
            }
        }
    }
    if (d[t] >= VOCUC) return kq;                // không có đường đi

    vector<int> dinh;
    for (int v = t; v != -1; v = truoc[v]) dinh.push_back(v);
    reverse(dinh.begin(), dinh.end());

    double dai = 0;                              // độ dài thật, không tính phạt
    for (size_t i = 0; i + 1 < dinh.size(); i++) dai += doThi.DoDai(dinh[i], dinh[i + 1]);

    kq.setDinh(dinh);
    kq.setM(dai);
    return kq;
}

double Dijkstra::TiLeTrung(const Duong& a, const Duong& b) const {
    if (a.getM() <= 0) return 1;
    const vector<int>& pa = a.getDinh();
    const vector<int>& pb = b.getDinh();

    set<pair<int, int>> canhCuaB;
    for (size_t i = 0; i + 1 < pb.size(); i++)
        canhCuaB.insert({min(pb[i], pb[i + 1]), max(pb[i], pb[i + 1])});

    double trung = 0;
    for (size_t i = 0; i + 1 < pa.size(); i++) {
        int u = pa[i], v = pa[i + 1];
        if (canhCuaB.count({min(u, v), max(u, v)})) trung += doThi.DoDai(u, v);
    }
    return trung / a.getM();
}

// Tìm đường ngắn nhất -> phạt các đoạn vừa đi (nhân 1,5) -> tìm lại -> ...
// Chỉ nhận đường mới nếu dài <= 1,5 lần đường ngắn nhất và trùng <= 80% đường đã có.
// Đây là cách gợi ý đường thay thế, không phải thuật toán k đường ngắn nhất chính xác.
vector<Duong> Dijkstra::CacDuong(int s, int t) {
    vector<Duong> ds;
    doThi.XoaPhat();
    for (int lan = 0; lan < 15 && ds.size() < 3; lan++) {
        Duong p = TimDuong(s, t);
        if (p.Rong()) break;
        bool nhan = true;
        if (!ds.empty() && p.getM() > ds[0].getM() * 1.5) nhan = false;
        for (const Duong& c : ds) if (TiLeTrung(p, c) > 0.8) nhan = false;
        if (nhan) ds.push_back(p);
        const vector<int>& d = p.getDinh();
        for (size_t i = 0; i + 1 < d.size(); i++) doThi.PhatCanh(d[i], d[i + 1], 1.5);
    }
    doThi.XoaPhat();
    sort(ds.begin(), ds.end(), [](const Duong& a, const Duong& b) { return a.getM() < b.getM(); });
    return ds;
}