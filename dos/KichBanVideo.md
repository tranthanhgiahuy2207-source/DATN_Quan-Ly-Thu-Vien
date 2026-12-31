**Sinh viên: Trần Thanh Gia Huy - MSSV: DH52400540**

# Kịch bản video demo (5 - 10 phút)

Chuẩn bị: chạy `make` rồi `make run`. Nạp dữ liệu mẫu bằng menu 6 -> 3 trước khi quay. Quay màn hình terminal, cỡ chữ đủ lớn để đọc được.

| Thời lượng | Nội dung | Thao tác trên chương trình | Lời thuyết minh gợi ý |
|---|---|---|---|
| 0:00 - 0:30 | Giới thiệu | Mở đầu bằng banner và menu chính | Đề tài, ngôn ngữ C++, dữ liệu lưu bằng file, không dùng CSDL |
| 0:30 - 1:30 | Kiến trúc | Mở `docs/Design.md` (sơ đồ module) | Các module, CTDL dùng ở đâu |
| 1:30 - 2:30 | Quản lý sách | Menu 1: in theo ISBN (AVL), in theo tên (BST), tìm một ISBN | AVL giữ cân bằng O(log n); BST cho thứ tự theo tên |
| 2:30 - 3:15 | Độc giả | Menu 2: tìm độc giả theo CMND, thêm một độc giả mới (thẻ VIP) | Bảng băm separate chaining, tra cứu theo CMND |
| 3:15 - 5:00 | Mượn - trả | Menu 3: lập phiếu mượn cho độc giả VIP; thử mượn sách đã hết; trả sách trễ hạn để hiện tiền phạt | Các ràng buộc: số sách, số ngày, quá hạn, sách hết; phạt 5.000 VND/ngày |
| 5:00 - 6:00 | Gợi ý | Menu 5: tìm theo đầu tên "Lập"; gợi ý sách cùng thể loại | Trie (CTDL tự tìm hiểu); đồ thị với BFS |
| 6:00 - 7:00 | Thống kê | Menu 4: lượt mượn theo tháng; top 10 sách | Dữ liệu duyệt từ danh sách liên kết |
| 7:00 - 7:45 | Lưu trữ | Menu 6: lưu ngay, sao lưu; thoát rồi chạy lại để chứng minh dữ liệu còn | Ghi nguyên tử qua file .tmp; sao lưu theo ngày |
| 7:45 - 8:30 | Kiểm thử và hiệu năng | Chạy `make test` (3.110 kiểm tra) và `make bench` | Kết quả đo: bảng băm nhanh nhất khi tra cứu theo khóa |
| 8:30 - 9:00 | Kết luận | Quay lại menu chính, thoát | Tóm tắt kết quả, hướng phát triển |

Lưu ý khi quay:
- Mỗi phần nên nói ngắn gọn, khoảng 30 - 60 giây.
- Nếu quay nhiều lần, ghi lại thời điểm nạp dữ liệu mẫu để các lần quay có kết quả giống nhau.
- Xuất video dạng MP4, dung lượng hợp lý.
