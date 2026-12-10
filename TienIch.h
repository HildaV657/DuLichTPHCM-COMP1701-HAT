// TIỆN ÍCH: đổi chuỗi UTF-8, đọc thuộc tính XML, định dạng số
#pragma once
#include <string>
using std::string;
using std::wstring;

wstring Rong(const string& s);                          // UTF-8 -> UTF-16 (để hiện tiếng Việt)
string DocThuocTinh(const string& dong, const char* ten);   // lấy giá trị thuộc tính trong 1 dòng XML
wstring So(double x);                                   // số làm tròn -> chuỗi
wstring Met(double m);                                  // "1234 m"