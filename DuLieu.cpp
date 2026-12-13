#include "DuLieu.h"
using namespace std;

DiaDiem::DiaDiem(const wchar_t* ten, char loai, int x, int y)
    : ten(ten), loai(loai), x(x), y(y) {}

const wchar_t* DiaDiem::getTen() const { return ten; }
char DiaDiem::getLoai() const { return loai; }
int DiaDiem::getX() const { return x; }
int DiaDiem::getY() const { return y; }

const DiaDiem DIADIEM[N] = {
    {L"Chợ Bến Thành", 'T', 357, 533},
    {L"Dinh Độc Lập", 'T', 294, 426},
    {L"Nhà thờ Đức Bà", 'N', 380, 359},
    {L"Bưu điện Thành phố", 'T', 403, 357},
    {L"Bảo tàng Chứng tích Chiến tranh", 'B', 219, 367},
    {L"Nhà hát Thành phố", 'B', 478, 433},
    {L"Phố đi bộ Nguyễn Huệ", 'T', 487, 497},
    {L"Tháp Bitexco", 'T', 506, 554},
    {L"Thảo Cầm Viên", 'C', 524, 174},
    {L"Chùa Ngọc Hoàng", 'N', 361, 70},
    {L"Nhà thờ Tân Định", 'N', 187, 153},
    {L"Hồ Con Rùa", 'C', 308, 293},
    {L"Công viên Tao Đàn", 'C', 229, 485},
    {L"Bến Nhà Rồng", 'B', 562, 635}
};