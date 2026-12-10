// LỘ TRÌNH: xử lý lựa chọn của người dùng, tìm thứ tự tham quan, so sánh các đường
#pragma once
#include <string>
#include <vector>
#include "Dijkstra.h"
#include "DuLieu.h"
using std::wstring;
using std::vector;

extern bool chon[N];                     // điểm người dùng đã chọn
extern int batDau;                       // điểm xuất phát
extern vector<Duong> veDuong;            // các đường sẽ được vẽ (1 đường nếu nhiều điểm, tối đa 3 nếu 1 điểm đến)

wstring SoSanhCacDuong(int a, int b);                // 1 điểm đến: liệt kê và so sánh các đường
wstring LoTrinhNhieuDiem(const vector<int>& dsChon); // nhiều điểm: thứ tự ngắn nhất + đường thực tế
bool TimDuong(wstring& kq);                          // bấm nút TÌM ĐƯỜNG; false nếu có lỗi (kq là thông báo)
