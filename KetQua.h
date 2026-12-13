// KẾT QUẢ DẠNG CHỮ: chỉ dẫn "đi bao xa trên đường nào"
#pragma once
#include <string>
#include <vector>
#include "DoThi.h"
using namespace std;

class KetQua
{
private:
    const DoThi& doThi;
    int TenCanh(int u, int v) const;

public:
    KetQua(const DoThi& doThi);

    wstring ChiDan(const vector<int>& p, int& soDoan) const;  // soDoan = số đoạn (đổi đường = soDoan - 1)
    double ChimBay(int a, int b) const;                       // khoảng cách đường thẳng giữa 2 địa điểm
};