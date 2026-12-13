// TIỆN ÍCH: đổi chuỗi UTF-8, đọc thuộc tính XML, định dạng số
#pragma once
#include <string>
using namespace std;

class TienIch
{
public:
    static wstring Rong(const string& s);                             // UTF-8 -> UTF-16
    static string DocThuocTinh(const string& dong, const char* ten);  // lấy thuộc tính trong 1 dòng XML
    static wstring So(double x);                                      // số làm tròn -> chuỗi
    static wstring Met(double m);                                     // "1234 m"
};