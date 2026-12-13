#include "CuaSoWin.h"
#include "TienIch.h"
using namespace std;

wstring TienIch::Rong(const string& s) {
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), NULL, 0);
    wstring w(n, 0);
    if (n) MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &w[0], n);
    return w;
}

// Ví dụ lat="10.77" -> "10.77"
string TienIch::DocThuocTinh(const string& dong, const char* ten) {
    string khoa = string(" ") + ten + "=\"";
    size_t a = dong.find(khoa);
    if (a == string::npos) return "";
    a += khoa.size();
    size_t b = dong.find('"', a);
    if (b == string::npos) return "";
    string v = dong.substr(a, b - a);
    const char* thay[][2] = {{"&apos;", "'"}, {"&quot;", "\""}, {"&amp;", "&"}};
    for (auto& t : thay)
        for (size_t p; (p = v.find(t[0])) != string::npos;) v.replace(p, string(t[0]).size(), t[1]);
    return v;
}

wstring TienIch::So(double x) { return to_wstring((long long)(x + 0.5)); }

wstring TienIch::Met(double m) { return So(m) + L" m"; }