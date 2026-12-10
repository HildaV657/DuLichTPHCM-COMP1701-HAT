#include "LoTrinh.h"
#include <algorithm>
#include <cmath>
#include "DoThi.h"
#include "KetQua.h"
#include "TienIch.h"

bool chon[N];
int batDau = 0;
vector<Duong> veDuong;

// ---- nhiều điểm: thử mọi thứ tự tham quan (quay lui) như bản cũ ----
double D[N][N];                          // D[a][b] = độ dài đường thực tế ngắn nhất từ địa điểm a đến b (mét)
int soDiem;                              // số điểm cần tham quan
int thuTu[N], totNhat[N];
bool daDi[N];
double mTotNhat;

void Thu(int k, int u, double m) {
    if (m >= mTotNhat) return;                       // đã dài hơn phương án tốt nhất -> bỏ
    if (k == soDiem) {
        double tong = m + D[u][batDau];              // cộng đường quay về
        if (tong < mTotNhat) {
            mTotNhat = tong;
            for (int i = 0; i < soDiem; i++) totNhat[i] = thuTu[i];
        }
        return;
    }
    for (int v = 0; v < N; v++)
        if (chon[v] && v != batDau && !daDi[v]) {
            daDi[v] = true;
            thuTu[k] = v;
            Thu(k + 1, v, m + D[u][v]);
            daDi[v] = false;
        }
}

// 1 điểm đến: liệt kê và so sánh các đường đi thực tế
wstring SoSanhCacDuong(int a, int b) {
    veDuong = CacDuong(nutDiem[a], nutDiem[b]);
    if (veDuong.empty()) return L"Không có đường đi giữa hai điểm này.";
    const wchar_t* mau[3] = {L"xanh dương", L"cam", L"tím"};
    int n = (int)veDuong.size();
    double ngan = veDuong[0].m, cb = ChimBay(a, b);
    int doi[3] = {0, 0, 0};

    wstring s = L"TỪ " + wstring(TEN[a]) + L" ĐẾN " + TEN[b] + L"\r\n";
    s += L"Tìm được " + std::to_wstring(n) + L" đường đi thực tế.\r\n";
    s += L"(Đường chim bay như bản cũ: " + Met(cb) + L")\r\n";
    wstring chiTiet;
    for (int k = 0; k < n; k++) {
        int soDoan;
        wstring ds = ChiDan(veDuong[k].dinh, soDoan);
        doi[k] = std::max(0, soDoan - 1);
        chiTiet += L"\r\nĐƯỜNG " + std::to_wstring(k + 1) + L" (" + mau[k] + L")" + (k == 0 ? L" - NGẮN NHẤT" : L"") + L"\r\n";
        chiTiet += L"  Dài " + Met(veDuong[k].m) + L", đổi đường " + std::to_wstring(doi[k]) + L" lần\r\n";
        if (k > 0)
            chiTiet += L"  Hơn đường 1: +" + Met(veDuong[k].m - ngan) + L" (+" + So((veDuong[k].m / ngan - 1) * 100) +
                       L"%), trùng đường 1: " + So(TiLeTrung(veDuong[k], veDuong[0]) * 100) + L"%\r\n";
        chiTiet += ds;
    }
    s += chiTiet;

    int it = 0;                                      // đường ít đổi đường nhất (dễ đi nhất)
    for (int k = 1; k < n; k++) if (doi[k] < doi[it]) it = k;
    s += L"\r\nSO SÁNH\r\n  Ngắn nhất: đường 1 (" + Met(ngan) + L")\r\n";
    s += L"  Ít đổi đường nhất: đường " + std::to_wstring(it + 1) + L" (" + std::to_wstring(doi[it]) + L" lần)\r\n";
    s += L"  Đi thực tế dài hơn đường chim bay: " + So((ngan / cb - 1) * 100) + L"% (đường 1)\r\n";
    return s;
}

// Nhiều điểm: tìm thứ tự ngắn nhất rồi đi theo đường thực tế
wstring LoTrinhNhieuDiem(const vector<int>& dsChon) {
    XoaPhat();
    vector<int> tatCa = dsChon;
    tatCa.push_back(batDau);
    for (int a : tatCa)
        for (int b : tatCa) D[a][b] = (a == b) ? 0 : Dijkstra(nutDiem[a], nutDiem[b]).m;
    soDiem = (int)dsChon.size();
    for (int i = 0; i < N; i++) daDi[i] = false;
    mTotNhat = VOCUC;
    Thu(0, batDau, 0);
    if (mTotNhat >= VOCUC) return L"Không tìm được lộ trình.";

    vector<int> thu(1, batDau);                      // thứ tự: xuất phát -> các điểm -> quay về
    for (int i = 0; i < soDiem; i++) thu.push_back(totNhat[i]);
    thu.push_back(batDau);

    Duong tong;
    double cb = 0;
    wstring chang;
    for (size_t i = 0; i + 1 < thu.size(); i++) {
        Duong p = Dijkstra(nutDiem[thu[i]], nutDiem[thu[i + 1]]);
        int soDoan;
        chang += L"\r\nChặng " + std::to_wstring(i + 1) + L": " + TEN[thu[i]] + L" → " + TEN[thu[i + 1]] + L" (" + Met(p.m) + L")\r\n" + ChiDan(p.dinh, soDoan);
        tong.dinh.insert(tong.dinh.end(), p.dinh.begin(), p.dinh.end());
        cb += ChimBay(thu[i], thu[i + 1]);
    }
    tong.m = mTotNhat;
    veDuong.push_back(tong);
    wstring s = L"LỘ TRÌNH THAM QUAN (đường thực tế)\r\n";
    s += L"Tổng quãng đường: " + Met(mTotNhat) + L"\r\n";
    return s + chang;
}

bool TimDuong(wstring& kq) {
    veDuong.clear();
    if (!coDuong) { kq = L"Chưa có dữ liệu đường phố.\r\nChạy taobando.bat (cần mạng) rồi mở lại chương trình."; return false; }
    vector<int> dsChon;
    for (int i = 0; i < N; i++) if (chon[i] && i != batDau) dsChon.push_back(i);
    if (dsChon.empty() || dsChon.size() > 9) { kq = L"Hãy chọn từ 1 đến 9 điểm."; return false; }
    kq = dsChon.size() == 1 ? SoSanhCacDuong(batDau, dsChon[0]) : LoTrinhNhieuDiem(dsChon);
    return true;
}