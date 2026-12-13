// DỮ LIỆU: các địa điểm tham quan và hằng số bản đồ
#pragma once

class DiaDiem
{
private:
    const wchar_t* ten;
    char loai;      // 'N' = nhà thờ/chùa, 'B' = bảo tàng/nhà hát, 'C' = công viên, 'T' = tòa nhà
    int x, y;       // tọa độ trên ảnh bản đồ

public:
    DiaDiem(const wchar_t* ten, char loai, int x, int y);

    const wchar_t* getTen() const;
    char getLoai() const;
    int getX() const;
    int getY() const;
};

const int N = 14;
extern const DiaDiem DIADIEM[N];

const double VOCUC = 1e18;
const double PI = 3.14159265358979323846;
const double MET_1_DIEM = 4.69;
const double GOC_X = 6680191, GOC_Y = 3941262;
const double CO = 256.0 * 32768;