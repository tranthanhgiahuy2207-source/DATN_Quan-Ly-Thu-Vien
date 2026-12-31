#ifndef LIBRARY_UTILS_H
#define LIBRARY_UTILS_H

#include <cstddef>
#include <string>
#include <vector>

#include "models.h"

// Các hàm tiện ích: xử lý chuỗi, kiểm tra dữ liệu, nhập liệu từ console.
namespace util {

const long long FINE_PER_DAY = 2000;  // tiền phạt mỗi ngày quá hạn (VND)

std::string trim(const std::string& s);
std::string toLower(const std::string& s);                 // chỉ đổi chữ ASCII
std::vector<std::string> split(const std::string& s, char delim);
std::string normalizeIsbn(const std::string& s);           // bỏ dấu '-' và khoảng trắng

bool isValidIsbn(const std::string& s);      // 10 hoặc 13 ký tự
bool isValidCardId(const std::string& s);    // 9 hoặc 12 chữ số
bool isValidEmail(const std::string& s);     // rỗng hoặc có dạng a@b.c
bool isValidPhone(const std::string& s);     // 9-11 chữ số
bool parseInt(const std::string& s, int& out);

const char* cardTypeName(int type);
int maxBooksFor(int type);                   // số sách tối đa được mượn cùng lúc
int loanDaysFor(int type);                   // số ngày mượn

std::string formatVnd(long long amount);     // 12.000 đ
size_t displayWidth(const std::string& s);   // đếm ký tự UTF-8 (không đếm byte)
std::string fitWidth(const std::string& s, size_t width);  // cắt/đệm để căn bảng

std::string readLine(const std::string& prompt);           // ném std::runtime_error khi EOF
int readInt(const std::string& prompt, int lo, int hi);    // lặp đến khi hợp lệ
bool confirm(const std::string& prompt);

}  // namespace util

#endif
