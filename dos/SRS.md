# Đặc tả yêu cầu phần mềm (SRS) - Quản lý thư viện

## 1. Mục đích
Chương trình console bằng C++ giúp thủ thư quản lý sách, độc giả, việc mượn - trả và thống kê.
Dữ liệu lưu trên file nhị phân (.dat) và văn bản (.txt), không sử dụng cơ sở dữ liệu.

## 2. Đối tượng sử dụng
- Thủ thư: thao tác toàn bộ chức năng.
- Sinh viên làm đồ án: dùng để chấm và kiểm thử các CTDL.

## 3. Yêu cầu chức năng

| Mã | Yêu cầu | Trạng thái |
|----|---------|-----------|
| F1 | Thêm / sửa / xóa sách (ISBN, tên, tác giả, thể loại, năm XB, số lượng) | Có |
| F2 | Tìm sách theo ISBN | Có |
| F3 | In danh mục sách theo ISBN và theo tên | Có |
| F4 | Tìm sách theo tiền tố tên (autocomplete) | Có |
| F5 | Import / export danh mục sách ra file văn bản | Có |
| F6 | Thêm / sửa / xóa độc giả (CMND, họ tên, email, SĐT, loại thẻ) | Có |
| F7 | Tìm độc giả theo CMND; thống kê theo loại thẻ | Có |
| F8 | Lập phiếu mượn (mã phiếu, CMND, ISBN, ngày mượn, hạn trả) | Có |
| F9 | Trả sách, cập nhật trạng thái, tính tiền phạt quá hạn | Có |
| F10 | Kiểm tra ràng buộc: quá hạn, vượt số lượng cho phép, sách đã hết | Có |
| F11 | Thống kê lượt mượn theo tháng, thể loại, độc giả | Có |
| F12 | Top 10 sách và top 10 độc giả mượn nhiều nhất | Có |
| F13 | Xuất báo cáo ra file văn bản | Có |
| F14 | Gợi ý sách cùng thể loại (BFS/DFS trên đồ thị) | Có |
| F15 | Gợi ý sách liên quan dựa trên lịch sử mượn | Có |
| F16 | Tự đọc dữ liệu khi khởi động, tự ghi khi thay đổi và khi thoát | Có |
| F17 | Sao lưu dữ liệu theo ngày | Có |
| F18 | Đăng nhập phân quyền; giao diện màu; đa ngôn ngữ | Mở rộng (chưa làm) |

## 4. Quy tắc nghiệp vụ

| Loại thẻ | Số sách tối đa cùng lúc | Số ngày mượn |
|----------|------------------------|--------------|
| Sinh viên (0) | 3 | 14 |
| Giảng viên (1) | 5 | 30 |
| Khách (2) | 2 | 7 |

- Tiền phạt: 2.000 đ cho mỗi ngày quá hạn.
- Độc giả đang có sách quá hạn không được mượn thêm.
- Không mượn cùng một đầu sách hai lần khi chưa trả.
- Không xóa sách hoặc độc giả khi còn phiếu mượn chưa trả.
- Số lượng bản không được thấp hơn số bản đang mượn.

## 5. Yêu cầu phi chức năng
- Ngôn ngữ C++17 (đề yêu cầu tối thiểu C++11; C++17 dùng cho std::filesystem khi sao lưu).
- Dữ liệu nhập sai phải được báo lỗi, không làm chương trình dừng đột ngột.
- File dữ liệu bị hỏng: chương trình báo lỗi và không ghi đè dữ liệu.
- Ghi dữ liệu qua file tạm rồi đổi tên để tránh mất dữ liệu khi bị ngắt đột ngột.
- Thời gian phản hồi mọi thao tác trên bộ dữ liệu cỡ vài chục nghìn bản ghi: dưới 1 giây.

## 6. Ràng buộc
- Không dùng MySQL, SQL Server, SQLite hay bất kỳ CSDL nào.
- Không dùng thư viện CTDL có sẵn (std::map, std::unordered_map chỉ dùng trong đồ thị và phép tính phụ trợ; các CTDL bắt buộc đều tự cài đặt).
