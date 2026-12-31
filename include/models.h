#ifndef LIBRARY_MODELS_H
#define LIBRARY_MODELS_H

#include <string>

// Ngày dương lịch. Phép tính ngày dùng số ngày kể từ 01/01/1970.
struct Date {
    int year = 0;
    int month = 0;
    int day = 0;

    bool isValid() const;
    long long toDays() const;
    static Date fromDays(long long days);
    Date addDays(int n) const { return fromDays(toDays() + n); }
    std::string toString() const;                        // dd/mm/yyyy
    static bool parse(const std::string& s, Date& out);  // dd/mm/yyyy
    static Date today();

    bool operator<(const Date& o) const { return toDays() < o.toDays(); }
};

// Sách: khóa chính là ISBN.
struct Book {
    std::string isbn;
    std::string title;
    std::string author;
    std::string genre;
    int year = 0;
    int quantity = 0;      // tổng số bản
    int available = 0;     // số bản đang có trên kệ
    int borrowCount = 0;   // tổng lượt mượn (phục vụ thống kê)
};

enum CardType { STUDENT = 0, LECTURER = 1, GUEST = 2 };

// Độc giả: khóa chính là CMND/CCCD.
struct Reader {
    std::string cardId;
    std::string name;
    std::string email;
    std::string phone;
    int cardType = STUDENT;
};

// Phiếu mượn.
struct Loan {
    std::string loanId;
    std::string cardId;
    std::string isbn;
    Date borrowDate;
    Date dueDate;
    Date returnDate;     // chỉ có ý nghĩa khi returned == true
    bool returned = false;
    long long fine = 0;  // tiền phạt (VND)
};

// Một giao dịch trong lịch sử (mượn hoặc trả).
struct Transaction {
    enum Type { BORROW = 0, RETURN = 1 };
    int type = BORROW;
    std::string loanId;
    std::string cardId;
    std::string isbn;
    Date date;
    long long fine = 0;
};

#endif
