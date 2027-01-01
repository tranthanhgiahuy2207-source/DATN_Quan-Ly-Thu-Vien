#!/usr/bin/env python3
"""Sinh dữ liệu mẫu TỔNG HỢP cho đồ án (không phải thông tin sách/người thật).

Chạy từ thư mục gốc dự án:  python3 tools/gen_sample_data.py
Tạo ra:
  data/sample_books.txt     ISBN|Tên|Tác giả|Thể loại|Năm|Số lượng      (64 sách)
  data/sample_readers.txt   CMND|Họ tên|Email|SĐT|LoạiThẻ               (20 độc giả)
  data/sample_borrows.txt   CMND|ISBN|Ngày mượn|Hạn trả|Ngày trả|Phạt   (30 phiếu)
"""
import datetime
import os
import random
import unicodedata

random.seed(2026)
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "data")

CATALOG = {
    "Lập trình": ["Lập trình C++ cơ bản", "Lập trình C++ nâng cao", "Lập trình Python cho người mới",
                  "Lập trình Java hướng đối tượng", "Lập trình Web với JavaScript", "Lập trình song song",
                  "Lập trình hàm", "Lập trình Android"],
    "Tin học": ["Cấu trúc dữ liệu và giải thuật", "Cây nhị phân tìm kiếm", "Bảng băm và ứng dụng",
                "Đồ thị và thuật toán", "Nhập môn trí tuệ nhân tạo", "Cơ sở dữ liệu quan hệ",
                "Mạng máy tính căn bản", "Hệ điều hành Linux"],
    "Toán học": ["Giải tích một biến", "Đại số tuyến tính", "Xác suất thống kê", "Toán rời rạc",
                 "Phương trình vi phân", "Lý thuyết số", "Hình học giải tích", "Logic toán"],
    "Khoa học": ["Vật lý đại cương", "Hóa học hữu cơ", "Sinh học tế bào", "Thiên văn học nhập môn",
                 "Lịch sử Trái Đất", "Vũ trụ quanh ta", "Khoa học vật liệu", "Năng lượng tái tạo"],
    "Tiểu thuyết": ["Đêm không ngủ", "Con đường xa", "Mùa hoa cải", "Bến sông chiều",
                    "Gió qua thung lũng", "Ngọn đèn đêm", "Người lữ khách", "Cánh đồng bất tận"],
    "Thiếu nhi": ["Chú chó nhỏ dũng cảm", "Phiêu lưu ở rừng xanh", "Cô bé quàng khăn", "Cậu bé ham học",
                  "Thế giới động vật", "Truyện cổ tích Việt Nam", "Bé tập vẽ", "Hành trình đến Mặt Trăng"],
    "Kinh tế": ["Nguyên lý kinh tế vi mô", "Quản trị tài chính", "Marketing căn bản", "Khởi nghiệp tinh gọn",
                "Kinh tế học hành vi", "Đầu tư cho người mới", "Thương mại điện tử", "Kế toán doanh nghiệp"],
    "Kỹ năng sống": ["Thói quen hiệu quả", "Nghệ thuật giao tiếp", "Quản lý thời gian", "Tư duy phản biện",
                     "Sống tối giản", "Tự tin trước đám đông", "Đọc nhanh hiểu sâu", "Học cách học"],
}

AUTHORS = ["Nguyễn Minh Khang", "Trần Thu Hà", "Lê Quốc Bảo", "Phạm Ngọc Anh", "Hoàng Gia Huy",
           "Vũ Thanh Tâm", "Đặng Hữu Phước", "Bùi Thị Lan", "Đỗ Minh Quân", "Ngô Thảo Vy",
           "Phan Đức Long", "Lương Kim Oanh", "Võ Anh Tuấn", "Huỳnh Mai Linh", "Dương Quang Trung"]

SURNAMES = ["Nguyễn", "Trần", "Lê", "Phạm", "Hoàng", "Huỳnh", "Phan", "Vũ", "Võ", "Đặng"]
MIDDLES = ["Văn", "Thị", "Minh", "Quốc", "Ngọc", "Thanh", "Hữu"]
GIVENS = ["An", "Bình", "Châu", "Dũng", "Hà", "Khang", "Lan", "Nam", "Phúc", "Quân",
          "Thảo", "Tuấn", "Uyên", "Vy", "Yến", "Hòa", "Đức", "Hương", "Long", "Mai"]

MAX_BOOKS = {0: 3, 1: 5, 2: 7}
LOAN_DAYS = {0: 14, 1: 30, 2: 60}
FINE_PER_DAY = 5000
TODAY = datetime.date(2026, 12, 30)


def ascii_slug(s):
    s = s.replace("đ", "d").replace("Đ", "D")
    s = unicodedata.normalize("NFD", s)
    return "".join(c for c in s if unicodedata.category(c) != "Mn").lower()


def fmt(d):
    return d.strftime("%d/%m/%Y")


def isbn13(used):
    while True:
        body = "978" + "".join(str(random.randint(0, 9)) for _ in range(9))
        total = sum(int(c) * (1 if i % 2 == 0 else 3) for i, c in enumerate(body))
        isbn = body + str((10 - total % 10) % 10)
        if isbn not in used:
            used.add(isbn)
            return isbn


def write(name, lines):
    path = os.path.join(ROOT, name)
    with open(path, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")
    print(f"  ghi {path} ({len(lines)} dòng)")


def main():
    os.makedirs(ROOT, exist_ok=True)
    used_isbn = set()

    # ----- Sách -----
    books = []
    for genre, titles in CATALOG.items():
        for title in titles:
            isbn = isbn13(used_isbn)
            books.append((isbn, title, random.choice(AUTHORS), genre,
                          random.randint(1990, 2025), random.randint(2, 5)))
    write("sample_books.txt",
          ["# ISBN|Tên sách|Tác giả|Thể loại|Năm XB|Số lượng"]
          + [f"{i}|{t}|{a}|{g}|{y}|{q}" for i, t, a, g, y, q in books])

    # ----- Độc giả -----
    readers = []
    used_cmnd = set()
    used_name = set()
    for i in range(20):
        while True:
            name = f"{random.choice(SURNAMES)} {random.choice(MIDDLES)} {random.choice(GIVENS)}"
            if name not in used_name:
                used_name.add(name)
                break
        cmnd = str(random.randint(100000000, 999999999))
        while cmnd in used_cmnd:
            cmnd = str(random.randint(100000000, 999999999))
        used_cmnd.add(cmnd)
        email = f"{ascii_slug(name.split()[-1])}{ascii_slug(name.split()[0])}{i + 1}@example.com"
        phone = "09" + "".join(str(random.randint(0, 9)) for _ in range(8))
        card = random.choices([0, 1, 2], weights=[6, 3, 1])[0]
        readers.append((cmnd, name, email, phone, card))
    write("sample_readers.txt",
          ["# CMND|Họ tên|Email|Số điện thoại|Loại thẻ (0=Thường,1=VIP,2=Cán bộ/GV)"]
          + [f"{c}|{n}|{e}|{p}|{t}" for c, n, e, p, t in readers])

    # ----- Phiếu mượn (ràng buộc: không vượt số bản, số sách tối đa, ngày mượn tối đa) -----
    qty = {b[0]: b[5] for b in books}
    active_book = {b[0]: 0 for b in books}
    active_reader = {r[0]: 0 for r in readers}
    loans_by_reader = {r[0]: set() for r in readers}
    card_of = {r[0]: r[4] for r in readers}
    records = []
    start = datetime.date(2026, 7, 1)
    while len(records) < 30:
        cmnd = random.choice(readers)[0]
        isbn = random.choice(books)[0]
        if active_reader[cmnd] >= MAX_BOOKS[card_of[cmnd]] or isbn in loans_by_reader[cmnd]:
            continue
        borrow = start + datetime.timedelta(days=random.randint(0, (datetime.date(2026, 12, 25) - start).days))
        days = random.randint(3, LOAN_DAYS[card_of[cmnd]])
        due = borrow + datetime.timedelta(days=days)
        returned = random.random() < 0.6
        ret = borrow + datetime.timedelta(days=random.randint(1, days + 12))
        if returned and ret > TODAY:
            returned = False
        if returned:
            fine = max(0, (ret - due).days) * FINE_PER_DAY
            records.append((borrow, f"{cmnd}|{isbn}|{fmt(borrow)}|{fmt(due)}|{fmt(ret)}|{fine}"))
        else:
            if active_book[isbn] >= qty[isbn]:
                continue
            active_book[isbn] += 1
            active_reader[cmnd] += 1
            records.append((borrow, f"{cmnd}|{isbn}|{fmt(borrow)}|{fmt(due)}|-|0"))
        loans_by_reader[cmnd].add(isbn)
    records.sort(key=lambda r: r[0])
    write("sample_borrows.txt",
          ["# CMND|ISBN|Ngày mượn|Hạn trả|Ngày trả (- nếu chưa trả)|Tiền phạt (VND)"]
          + [line for _, line in records])


if __name__ == "__main__":
    main()
