// Tham quan du lịch TP.HCM bằng thuật toán Dijkstra - bản cơ bản + ĐƯỜNG ĐI THỰC TẾ
#include "CuaSoWin.h"
#include "DoThi.h"
#include "GiaoDien.h"

int WINAPI WinMain(HINSTANCE hi, HINSTANCE, LPSTR, int hien) {
    coDuong = DocDuongPho("duongpho.osm");     // đọc đường phố trước (mất vài giây)
    return ChayGiaoDien(hi, hien);
}
