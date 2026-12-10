#include "DuLieu.h"

const wchar_t* TEN[N] = {
    L"Chợ Bến Thành", L"Dinh Độc Lập", L"Nhà thờ Đức Bà", L"Bưu điện Thành phố",
    L"Bảo tàng Chứng tích Chiến tranh", L"Nhà hát Thành phố", L"Phố đi bộ Nguyễn Huệ",
    L"Tháp Bitexco", L"Thảo Cầm Viên", L"Chùa Ngọc Hoàng", L"Nhà thờ Tân Định",
    L"Hồ Con Rùa", L"Công viên Tao Đàn", L"Bến Nhà Rồng"
};
// loại: 'N' = nhà thờ/chùa, 'B' = bảo tàng/nhà hát, 'C' = công viên, 'T' = tòa nhà
const char LOAI[N] = {'T','T','N','T','B','B','T','T','C','N','N','C','C','B'};
// tọa độ (x, y) của từng địa điểm trên ảnh bản đồ
const int X[N] = {357,294,380,403,219,478,487,506,524,361,187,308,229,562};
const int Y[N] = {533,426,359,357,367,433,497,554,174, 70,153,293,485,635};
