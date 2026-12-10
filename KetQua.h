// KẾT QUẢ DẠNG CHỮ: chỉ dẫn "đi bao xa trên đường nào"
#pragma once
#include <string>
#include <vector>
using std::wstring;
using std::vector;

wstring ChiDan(const vector<int>& p, int& soDoan);   // liệt kê các đoạn đường; soDoan = số đoạn (đổi đường = soDoan - 1)
double ChimBay(int a, int b);                         // khoảng cách đường thẳng giữa 2 địa điểm (cách làm của bản cũ)
