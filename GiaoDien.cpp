#include "GiaoDien.h"
#include <cstdlib>
#include <string>
#include "DuLieu.h"
using namespace std;

GiaoDien::GiaoDien(const DoThi& doThi, LoTrinh& loTrinh)
    : doThi(doThi), loTrinh(loTrinh), anhBanDo(NULL), oKetQua(NULL), fontGD(NULL), nenKetQua(NULL) {}

GiaoDien::~GiaoDien() {
    if (anhBanDo) DeleteObject(anhBanDo);
    if (fontGD) DeleteObject(fontGD);
    if (nenKetQua) DeleteObject(nenKetQua);
}

// Vẽ một đường đi thực tế (nhiều đoạn gấp khúc theo đúng hình dạng con đường)
// Có viền tối mỏng bao quanh để đường nổi rõ trên ảnh bản đồ
void GiaoDien::VeDuongDi(HDC dc, const vector<int>& dinh, int doDay, COLORREF mau) {
    if (dinh.size() < 2) return;
    vector<POINT> dsDiem;
    dsDiem.reserve(dinh.size());
    for (int u : dinh) {
        POINT q = {(LONG)doThi.getX(u), (LONG)doThi.getY(u)};
        dsDiem.push_back(q);
    }

    // Nét viền tối bên ngoài (chỉ dày thêm 2px, tức mỗi bên 1px, để không nặng nề)
    HPEN hPenVien = CreatePen(PS_SOLID, doDay + 2, RGB(30, 30, 30));
    HGDIOBJ hOldPen = SelectObject(dc, hPenVien);
    Polyline(dc, dsDiem.data(), (int)dsDiem.size());

    // Nét màu lõi bên trong
    HPEN hPenLoi = CreatePen(PS_SOLID, doDay, mau);
    SelectObject(dc, hPenLoi);
    Polyline(dc, dsDiem.data(), (int)dsDiem.size());

    SelectObject(dc, hOldPen);
    DeleteObject(hPenVien);
    DeleteObject(hPenLoi);
}

// Vẽ địa điểm: Pin tròn màu viền trắng + biểu tượng màu trắng
void GiaoDien::VeDiaDiem(HDC dc, int i) {
    int x = DIADIEM[i].getX(), y = DIADIEM[i].getY();
    COLORREF mauNen = RGB(0, 128, 128);            // Tòa nhà / Khác ('T')
    if (DIADIEM[i].getLoai() == 'N') mauNen = RGB(199, 21, 133); // Chùa / Nhà thờ ('N')
    if (DIADIEM[i].getLoai() == 'B') mauNen = RGB(106, 90, 205); // Bảo tàng / Nhà hát ('B')
    if (DIADIEM[i].getLoai() == 'C') mauNen = RGB(34, 139, 34);  // Công viên ('C')
    if (loTrinh.daChon(i)) mauNen = RGB(255, 140, 0);  // Được chọn
    if (i == loTrinh.getBatDau())   mauNen = RGB(220, 20, 60);   // Điểm xuất phát

    // Pin tròn màu + viền trắng (đã bỏ quầng đổ bóng vì tạo vòng xám đặc che bản đồ)
    HPEN hPenTrang = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HBRUSH hBrushNen = CreateSolidBrush(mauNen);
    HGDIOBJ hOldPen = SelectObject(dc, hPenTrang);
    HGDIOBJ hOldBrush = SelectObject(dc, hBrushNen);
    Ellipse(dc, x - 14, y - 14, x + 15, y + 15);

    // Biểu tượng tượng hình màu trắng
    SelectObject(dc, GetStockObject(NULL_PEN));
    SelectObject(dc, GetStockObject(WHITE_BRUSH));

    if (DIADIEM[i].getLoai() == 'N') {                      // Nhà thờ: Thánh giá + khối nhà
        Rectangle(dc, x - 1, y - 11, x + 3, y - 2);
        Rectangle(dc, x - 4, y - 9, x + 6, y - 6);
        Rectangle(dc, x - 6, y - 2, x + 8, y + 9);
    } else if (DIADIEM[i].getLoai() == 'C') {               // Công viên: Cái cây
        Ellipse(dc, x - 7, y - 10, x + 8, y + 3);
        Rectangle(dc, x - 2, y + 2, x + 3, y + 10);
    } else {                                   // Mái tam giác
        POINT tamGiacMai[3] = {{x - 9, y - 2}, {x, y - 10}, {x + 9, y - 2}};
        Polygon(dc, tamGiacMai, 3);
        if (DIADIEM[i].getLoai() == 'B') {                  // Bảo tàng: 3 cột trụ
            Rectangle(dc, x - 8, y - 1, x - 4, y + 9);
            Rectangle(dc, x - 2, y - 1, x + 2, y + 9);
            Rectangle(dc, x + 4, y - 1, x + 8, y + 9);
        } else {                               // Tòa nhà
            Rectangle(dc, x - 7, y - 2, x + 8, y + 9);
        }
    }

    SelectObject(dc, hOldPen);
    SelectObject(dc, hOldBrush);
    DeleteObject(hPenTrang);
    DeleteObject(hBrushNen);
}

// Vẽ nhãn tên địa điểm có khung nền tối bo góc
void GiaoDien::VeNhan(HDC dc, int i) {
    if (loTrinh.daChon(i) || i == loTrinh.getBatDau()) {
        int x = DIADIEM[i].getX(), y = DIADIEM[i].getY();
        SIZE kichThuocText;
        GetTextExtentPoint32W(dc, DIADIEM[i].getTen(), lstrlenW(DIADIEM[i].getTen()), &kichThuocText);
        int rong = kichThuocText.cx + 12; 
        int cao = kichThuocText.cy + 6;
        int nhanX = x - rong / 2;
        int nhanY = y + 17;
        if (nhanX < 4) nhanX = 4;                          // giữ nhãn trong vùng bản đồ, không bị cắt mép
        if (nhanX + rong > 756) nhanX = 756 - rong;
        if (nhanY + cao > 696) nhanY = y - 17 - cao;       // sát mép dưới thì đưa nhãn lên phía trên pin

        HBRUSH hBrushNhan = CreateSolidBrush(RGB(33, 37, 41));
        HPEN hPenNhan = CreatePen(PS_SOLID, 1, RGB(255, 255, 255));
        HGDIOBJ hOldBr = SelectObject(dc, hBrushNhan);
        HGDIOBJ hOldPen = SelectObject(dc, hPenNhan);
        RoundRect(dc, nhanX, nhanY, nhanX + rong, nhanY + cao, 6, 6);
        SelectObject(dc, hOldBr);
        SelectObject(dc, hOldPen);
        DeleteObject(hBrushNhan);
        DeleteObject(hPenNhan);

        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, (i == loTrinh.getBatDau()) ? RGB(255, 215, 0) : RGB(255, 255, 255));
        TextOutW(dc, nhanX + 6, nhanY + 3, DIADIEM[i].getTen(), lstrlenW(DIADIEM[i].getTen()));
    }
}

void GiaoDien::VeTatCa(HDC dc) {
    if (anhBanDo) {                            // dán ảnh bản đồ làm nền
        HDC dcBanDo = CreateCompatibleDC(dc);
        HGDIOBJ hOldBmp = SelectObject(dcBanDo, anhBanDo);
        BitBlt(dc, 0, 0, 760, 700, dcBanDo, 0, 0, SRCCOPY);
        SelectObject(dcBanDo, hOldBmp);
        DeleteDC(dcBanDo);
    } else {                                   // chưa có ảnh bản đồ: tô nền xám nhạt
        RECT rectBanDo = {0, 0, 760, 700};
        HBRUSH hBrushBg = CreateSolidBrush(RGB(240, 244, 248));
        FillRect(dc, &rectBanDo, hBrushBg);
        DeleteObject(hBrushBg);
    }

    int saveDC = SaveDC(dc);
    SelectObject(dc, GetStockObject(DEFAULT_GUI_FONT));
    IntersectClipRect(dc, 0, 0, 760, 700);     // không vẽ tràn sang bảng kết quả
    const vector<Duong>& veDuong = loTrinh.getVeDuong();
    const COLORREF mauDuong[3] = {RGB(25, 100, 230), RGB(240, 130, 0), RGB(140, 60, 190)};
    if (veDuong.size() == 1) {
        VeDuongDi(dc, veDuong[0].getDinh(), 6, mauDuong[0]);
    } else if (!veDuong.empty()) {
        // Đường dài vẽ trước và dày hơn, đường ngắn vẽ sau và mỏng hơn
        // -> đoạn trùng nhau hiện thành các lớp màu chồng lên nhau
        const int doDayDuong[3] = {4, 7, 10};
        int soDuong = (int)veDuong.size();
        if (soDuong > 3) soDuong = 3;          // tối đa 3 đường
        for (int k = soDuong - 1; k >= 0; k--) {
            VeDuongDi(dc, veDuong[k].getDinh(), doDayDuong[k], mauDuong[k]);
        }
    }

    if (!veDuong.empty()) {                    // nét mảnh nối địa điểm với đường gần nhất
        HPEN hPenNoi = CreatePen(PS_SOLID, 2, RGB(60, 60, 60));
        HGDIOBJ hOldPen = SelectObject(dc, hPenNoi);
        for (int i = 0; i < N; i++) {
            if (loTrinh.daChon(i) || i == loTrinh.getBatDau()) {
                int u = doThi.getNutDiem(i);
                if (u < 0) continue;
                MoveToEx(dc, DIADIEM[i].getX(), DIADIEM[i].getY(), NULL);
                LineTo(dc, (int)doThi.getX(u), (int)doThi.getY(u));
            }
        }
        SelectObject(dc, hOldPen);
        DeleteObject(hPenNoi);
    }
    RestoreDC(dc, saveDC);

    for (int i = 0; i < N; i++) VeDiaDiem(dc, i);
    for (int i = 0; i < N; i++) VeNhan(dc, i);
}

// ================= CỬA SỔ =================
const wchar_t* GiaoDien::HuongDan() const {
    if (!doThi.coDuong()) return L"CHƯA CÓ DỮ LIỆU ĐƯỜNG PHỐ (duongpho.osm)\r\n\r\nChạy taobando.bat (cần mạng) để tải, rồi mở lại chương trình.";
    return L"Chuột trái: chọn / bỏ chọn điểm\r\nChuột phải: điểm xuất phát\r\n\r\n"
           L"Chọn 1 điểm: so sánh các đường đi\r\nChọn nhiều điểm: lộ trình tham quan\r\nSau đó bấm TÌM ĐƯỜNG";
}

void GiaoDien::TaoDieuKhien(HWND h) {
    fontGD = CreateFontW(-14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                         DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                         CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    nenKetQua = CreateSolidBrush(RGB(245, 248, 252));

    HWND btnTimDuong = CreateWindowW(L"BUTTON", L"TÌM ĐƯỜNG", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 770, 10, 140, 35, h, (HMENU)1, NULL, NULL);
    HWND btnXoa = CreateWindowW(L"BUTTON", L"XÓA", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 920, 10, 140, 35, h, (HMENU)2, NULL, NULL);
    oKetQua = CreateWindowW(L"EDIT", HuongDan(), WS_CHILD | WS_VISIBLE | WS_BORDER | WS_VSCROLL | ES_MULTILINE | ES_READONLY, 770, 55, 290, 635, h, NULL, NULL, NULL);

    SendMessageW(btnTimDuong, WM_SETFONT, (WPARAM)fontGD, TRUE);
    SendMessageW(btnXoa, WM_SETFONT, (WPARAM)fontGD, TRUE);
    SendMessageW(oKetQua, WM_SETFONT, (WPARAM)fontGD, TRUE);
}

void GiaoDien::NhanNut(HWND h, int id) {
    if (id == 1) {
        wstring chuoiKetQua;
        if (loTrinh.TimDuong(chuoiKetQua)) SetWindowTextW(oKetQua, chuoiKetQua.c_str());
        else MessageBoxW(h, chuoiKetQua.c_str(), L"Thông báo", MB_OK);
    } else if (id == 2) {
        loTrinh.XoaChon();
        SetWindowTextW(oKetQua, HuongDan());
    } else {
        return;
    }
    InvalidateRect(h, NULL, FALSE);
}

void GiaoDien::NhanChuot(HWND h, UINT suKien, int mx, int my) {
    for (int i = N - 1; i >= 0; i--)       // duyệt ngược: pin vẽ sau nằm trên nên được ưu tiên
        if (abs(mx - DIADIEM[i].getX()) <= 14 && abs(my - DIADIEM[i].getY()) <= 14) {
            if (suKien == WM_LBUTTONDOWN) loTrinh.DoiChon(i);
            else loTrinh.setBatDau(i);
            SetWindowTextW(oKetQua, HuongDan());   // kết quả cũ không còn đúng
            InvalidateRect(h, NULL, FALSE);
            break;
        }
}

// Nút TÌM ĐƯỜNG màu xanh dương, XÓA màu đỏ
void GiaoDien::VeNut(LPDRAWITEMSTRUCT ds) {
    bool dangNhan = (ds->itemState & ODS_SELECTED) != 0;
    COLORREF mauNut;
    if (ds->CtlID == 1) mauNut = dangNhan ? RGB(21, 101, 192) : RGB(30, 136, 229);
    else                mauNut = dangNhan ? RGB(183, 28, 28) : RGB(229, 57, 53);

    FillRect(ds->hDC, &ds->rcItem, (HBRUSH)(COLOR_BTNFACE + 1));
    HBRUSH hBrushNut = CreateSolidBrush(mauNut);
    HPEN hPenNut = CreatePen(PS_SOLID, 1, mauNut);
    HGDIOBJ hOldBr = SelectObject(ds->hDC, hBrushNut);
    HGDIOBJ hOldPen = SelectObject(ds->hDC, hPenNut);
    RoundRect(ds->hDC, ds->rcItem.left, ds->rcItem.top, ds->rcItem.right, ds->rcItem.bottom, 8, 8);
    SelectObject(ds->hDC, hOldBr);
    SelectObject(ds->hDC, hOldPen);
    DeleteObject(hBrushNut);
    DeleteObject(hPenNut);

    wchar_t chu[64];
    GetWindowTextW(ds->hwndItem, chu, 64);
    HGDIOBJ hOldFont = SelectObject(ds->hDC, fontGD);
    SetBkMode(ds->hDC, TRANSPARENT);
    SetTextColor(ds->hDC, RGB(255, 255, 255));
    RECT rChu = ds->rcItem;
    if (dangNhan) OffsetRect(&rChu, 1, 1);
    DrawTextW(ds->hDC, chu, -1, &rChu, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(ds->hDC, hOldFont);
}

// Vẽ vào bộ nhớ tạm rồi chép 1 lần ra màn hình để không bị nháy
void GiaoDien::VeCuaSo(HWND h) {
    PAINTSTRUCT ps;
    HDC dc = BeginPaint(h, &ps);
    HDC memDC = CreateCompatibleDC(dc);
    HBITMAP memBmp = CreateCompatibleBitmap(dc, 760, 700);
    HGDIOBJ hOldBmp = SelectObject(memDC, memBmp);

    VeTatCa(memDC);

    BitBlt(dc, 0, 0, 760, 700, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, hOldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);
    EndPaint(h, &ps);
}

LRESULT GiaoDien::XuLy(HWND h, UINT suKien, WPARAM w, LPARAM l) {
    switch (suKien) {
    case WM_CREATE:
        TaoDieuKhien(h);
        return 0;
    case WM_COMMAND:
        NhanNut(h, LOWORD(w));
        return 0;
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
        NhanChuot(h, suKien, (short)LOWORD(l), (short)HIWORD(l));
        return 0;
    case WM_DRAWITEM:
        VeNut((LPDRAWITEMSTRUCT)l);
        return TRUE;
    case WM_CTLCOLORSTATIC:
        if ((HWND)l == oKetQua) {
            SetTextColor((HDC)w, RGB(33, 43, 54));
            SetBkColor((HDC)w, RGB(245, 248, 252));
            return (LRESULT)nenKetQua;
        }
        break;
    case WM_PAINT:
        VeCuaSo(h);
        return 0;
    case WM_ERASEBKGND: {                  // chỉ xóa nền phần ngoài bản đồ
        RECT rectClient;
        GetClientRect(h, &rectClient);
        RECT rectPhai = {760, 0, rectClient.right, rectClient.bottom};
        RECT rectDuoi = {0, 700, 760, rectClient.bottom};
        FillRect((HDC)w, &rectPhai, (HBRUSH)(COLOR_BTNFACE + 1));
        FillRect((HDC)w, &rectDuoi, (HBRUSH)(COLOR_BTNFACE + 1));
        return 1;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(h, suKien, w, l);
}

LRESULT CALLBACK GiaoDien::ThuTucCuaSo(HWND h, UINT suKien, WPARAM w, LPARAM l) {
    if (suKien == WM_NCCREATE) {           // lưu con trỏ đối tượng vào cửa sổ
        CREATESTRUCTW* cs = (CREATESTRUCTW*)l;
        SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)cs->lpCreateParams);
    }
    GiaoDien* gd = (GiaoDien*)GetWindowLongPtrW(h, GWLP_USERDATA);
    if (gd) return gd->XuLy(h, suKien, w, l);
    return DefWindowProcW(h, suKien, w, l);
}

int GiaoDien::Chay(HINSTANCE hi, int hien) {
    anhBanDo = (HBITMAP)LoadImageW(NULL, L"bando.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);

    WNDCLASSW lopCuaSo = {};                   // 1. đăng ký loại cửa sổ
    lopCuaSo.lpfnWndProc = ThuTucCuaSo;
    lopCuaSo.hInstance = hi;
    lopCuaSo.hCursor = LoadCursor(NULL, IDC_ARROW);
    lopCuaSo.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    lopCuaSo.lpszClassName = L"DuLich";
    RegisterClassW(&lopCuaSo);

    HWND hwndCuaSo = CreateWindowW(L"DuLich", L"Tham quan du lịch TP.HCM - đường đi thực tế",   // 2. tạo cửa sổ
                    WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN, 50, 20, 1086, 740, NULL, NULL, hi, this);
    if (!hwndCuaSo) return 1;
    ShowWindow(hwndCuaSo, hien);

    MSG thongDiep;                             // 3. vòng lặp nhận sự kiện
    while (GetMessageW(&thongDiep, NULL, 0, 0)) {
        TranslateMessage(&thongDiep);
        DispatchMessageW(&thongDiep);
    }
    return 0;
}