#include "LoTrinh.h"
#include <algorithm>
#include "TienIch.h"
using namespace std;

LoTrinh::LoTrinh(DoThi& doThi)
    : doThi(doThi), dijkstra(doThi), ketQua(doThi),
      chon(), batDau(0), D(), soDiem(0), thuTu(), totNhat(), daDi(), mTotNhat(VOCUC) {}

void LoTrinh::DoiChon(int i) {
    if (i < 0 || i >= N) return;
    chon[i] = !chon[i];
    veDuong.clear();
}

void LoTrinh::setBatDau(int i) {
    if (i < 0 || i >= N) return;
    batDau = i;
    veDuong.clear();
}

void LoTrinh::XoaChon() {
    for (int i = 0; i < N; i++) chon[i] = false;
    veDuong.clear();
}

bool LoTrinh::daChon(int i) const { return chon[i]; }
int LoTrinh::getBatDau() const { return batDau; }
const vector<Duong>& LoTrinh::getVeDuong() const { return veDuong; }

// Thử mọi thứ tự tham quan (quay lui)
void LoTrinh::Thu(int k, int u, double m) {
    if (m >= mTotNhat) return;                       // đã dài hơn phương án tốt nhất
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

// 1 điểm đến: liệt kê và so sánh các đường đi
wstring LoTrinh::SoSanhCacDuong(int a, int b) {
    veDuong = dijkstra.CacDuong(doThi.getNutDiem(a), doThi.getNutDiem(b));
    if (veDuong.empty()) return L"Không có đường đi giữa hai điểm này.";
    const wchar_t* mau[3] = {L"xanh dương", L"cam", L"tím"};
    int n = (int)veDuong.size();
    double ngan = veDuong[0].getM(), cb = ketQua.ChimBay(a, b);
    int doi[3] = {0, 0, 0};

    wstring s = L"TỪ " + wstring(DIADIEM[a].getTen()) + L" ĐẾN " + DIADIEM[b].getTen() + L"\r\n";
    s += L"Tìm được " + to_wstring(n) + L" đường đi thực tế.\r\n";
    s += L"(Đường chim bay: " + TienIch::Met(cb) + L")\r\n";
    for (int k = 0; k < n; k++) {
        int soDoan;
        wstring ds = ketQua.ChiDan(veDuong[k].getDinh(), soDoan);
        doi[k] = max(0, soDoan - 1);
        s += L"\r\nĐƯỜNG " + to_wstring(k + 1) + L" (" + mau[k] + L")" + (k == 0 ? L" - NGẮN NHẤT" : L"") + L"\r\n";
        s += L"  Dài " + TienIch::Met(veDuong[k].getM()) + L", đổi đường " + to_wstring(doi[k]) + L" lần\r\n";
        if (k > 0)
            s += L"  Hơn đường 1: +" + TienIch::Met(veDuong[k].getM() - ngan) +
                 L" (+" + TienIch::So((veDuong[k].getM() / ngan - 1) * 100) +
                 L"%), trùng đường 1: " + TienIch::So(dijkstra.TiLeTrung(veDuong[k], veDuong[0]) * 100) + L"%\r\n";
        s += ds;
    }

    int it = 0;                                      // đường ít đổi đường nhất
    for (int k = 1; k < n; k++) if (doi[k] < doi[it]) it = k;
    s += L"\r\nSO SÁNH\r\n  Ngắn nhất: đường 1 (" + TienIch::Met(ngan) + L")\r\n";
    s += L"  Ít đổi đường nhất: đường " + to_wstring(it + 1) + L" (" + to_wstring(doi[it]) + L" lần)\r\n";
    s += L"  Đi thực tế dài hơn đường chim bay: " + TienIch::So((ngan / cb - 1) * 100) + L"% (đường 1)\r\n";
    return s;
}

// Nhiều điểm: tìm thứ tự ngắn nhất rồi đi theo đường thực tế
wstring LoTrinh::NhieuDiem(const vector<int>& dsChon) {
    doThi.XoaPhat();
    vector<int> tatCa = dsChon;
    tatCa.push_back(batDau);
    for (int a : tatCa)
        for (int b : tatCa)
            D[a][b] = (a == b) ? 0 : dijkstra.TimDuong(doThi.getNutDiem(a), doThi.getNutDiem(b)).getM();
    soDiem = (int)dsChon.size();
    for (int i = 0; i < N; i++) daDi[i] = false;
    mTotNhat = VOCUC;
    Thu(0, batDau, 0);
    if (mTotNhat >= VOCUC) return L"Không tìm được lộ trình.";

    vector<int> thu(1, batDau);                      // xuất phát -> các điểm -> quay về
    for (int i = 0; i < soDiem; i++) thu.push_back(totNhat[i]);
    thu.push_back(batDau);

    Duong tong;
    wstring chang;
    for (size_t i = 0; i + 1 < thu.size(); i++) {
        Duong p = dijkstra.TimDuong(doThi.getNutDiem(thu[i]), doThi.getNutDiem(thu[i + 1]));
        int soDoan;
        chang += L"\r\nChặng " + to_wstring(i + 1) + L": " + DIADIEM[thu[i]].getTen() + L" → " +
                 DIADIEM[thu[i + 1]].getTen() + L" (" + TienIch::Met(p.getM()) + L")\r\n" +
                 ketQua.ChiDan(p.getDinh(), soDoan);
        tong.Noi(p);
    }
    tong.setM(mTotNhat);
    veDuong.push_back(tong);
    wstring s = L"LỘ TRÌNH THAM QUAN (đường thực tế)\r\n";
    s += L"Tổng quãng đường: " + TienIch::Met(mTotNhat) + L"\r\n";
    return s + chang;
}

bool LoTrinh::TimDuong(wstring& kq) {
    veDuong.clear();
    if (!doThi.coDuong()) {
        kq = L"Chưa có dữ liệu đường phố.\r\nChạy taobando.bat (cần mạng) rồi mở lại chương trình.";
        return false;
    }
    vector<int> dsChon;
    for (int i = 0; i < N; i++) if (chon[i] && i != batDau) dsChon.push_back(i);
    if (dsChon.empty() || dsChon.size() > 9) { kq = L"Hãy chọn từ 1 đến 9 điểm."; return false; }
    kq = dsChon.size() == 1 ? SoSanhCacDuong(batDau, dsChon[0]) : NhieuDiem(dsChon);
    return true;
}