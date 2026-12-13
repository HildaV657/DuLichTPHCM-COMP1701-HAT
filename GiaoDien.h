// GIAO DIỆN: cửa sổ Windows (Win32 + GDI): vẽ bản đồ, nhận chuột, nút bấm, ô kết quả
#pragma once
#include "CuaSoWin.h"
#include <vector>
#include "DoThi.h"
#include "LoTrinh.h"
using namespace std;

class GiaoDien
{
private:
    const DoThi& doThi;
    LoTrinh& loTrinh;
    HBITMAP anhBanDo;
    HWND oKetQua;
    HFONT fontGD;           // font cho nút và ô kết quả
    HBRUSH nenKetQua;       // màu nền ô kết quả

    void VeDuongDi(HDC dc, const vector<int>& dinh, int doDay, COLORREF mau);
    void VeDiaDiem(HDC dc, int i);
    void VeNhan(HDC dc, int i);
    void VeTatCa(HDC dc);
    const wchar_t* HuongDan() const;

    void TaoDieuKhien(HWND h);
    void NhanNut(HWND h, int id);
    void NhanChuot(HWND h, UINT suKien, int mx, int my);
    void VeNut(LPDRAWITEMSTRUCT ds);
    void VeCuaSo(HWND h);
    LRESULT XuLy(HWND h, UINT suKien, WPARAM w, LPARAM l);

    // Windows chỉ gọi được hàm static; hàm này chuyển sự kiện vào đối tượng
    static LRESULT CALLBACK ThuTucCuaSo(HWND h, UINT suKien, WPARAM w, LPARAM l);

public:
    GiaoDien(const DoThi& doThi, LoTrinh& loTrinh);
    ~GiaoDien();

    int Chay(HINSTANCE hi, int hien);   // tạo cửa sổ và chạy vòng lặp sự kiện
};