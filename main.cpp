#include "CuaSoWin.h"
#include "DoThi.h"
#include "GiaoDien.h"
#include "LoTrinh.h"
using namespace std;

int WINAPI WinMain(HINSTANCE hi, HINSTANCE, LPSTR, int hien) {
    DoThi doThi;
    doThi.DocDuongPho("duongpho.osm");     // đọc đường phố trước (mất vài giây)
    LoTrinh loTrinh(doThi);
    GiaoDien giaoDien(doThi, loTrinh);
    return giaoDien.Chay(hi, hien);
}