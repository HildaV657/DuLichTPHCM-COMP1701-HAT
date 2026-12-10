// THUẬT TOÁN: Dijkstra và tìm các đường đi thay thế
#pragma once
#include <vector>
using std::vector;

struct Duong {
    vector<int> dinh;                    // các đỉnh đi qua, từ đầu đến cuối
    double m = 1e18;                     // độ dài thật (mét), 1e18 = chưa có đường
};

void XoaPhat();                                          // đặt lại mọi hệ số phạt về 1
Duong Dijkstra(int s, int t);                            // đường ngắn nhất từ đỉnh s đến đỉnh t
double TiLeTrung(const Duong& a, const Duong& b);        // phần trăm (0..1) của a trùng với b
vector<Duong> CacDuong(int s, int t);                    // tối đa 3 đường khác nhau từ s đến t
