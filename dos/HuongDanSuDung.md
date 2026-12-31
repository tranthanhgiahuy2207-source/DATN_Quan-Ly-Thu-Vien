**Sinh viên: Trần Thanh Gia Huy - MSSV: DH52400540**

# Hướng dẫn sử dụng - Quản lý thư viện

## 1. Chuẩn bị
1. Biên dịch: mở terminal tại thư mục dự án, chạy `make`. Chương trình nằm tại `build/library`.
2. Chạy: `make run` hoặc `./build/library` (dữ liệu lấy từ thư mục `data/`).
3. Lần đầu chạy, nạp dữ liệu mẫu: chọn **6** (Lưu trữ) rồi **3** (Nạp dữ liệu mẫu). Chương trình nạp 64 sách, 20 độc giả và 30 phiếu mượn.
4. Trên Windows, chạy `chcp 65001` trước khi mở chương trình để hiển thị tiếng Việt đúng.

Dữ liệu được ghi tự động sau mỗi thao tác làm thay đổi dữ liệu và khi thoát. Chọn **0** ở menu chính để thoát.

## 1A. Đăng nhập và phân quyền
Khi khởi động, nhập tên đăng nhập và mật khẩu (tối đa ba lần thử). Tài khoản mặc định ở lần chạy đầu:

| Tài khoản | Mật khẩu | Vai trò |
|---|---|---|
| admin | admin123 | Admin: toàn bộ chức năng |
| thuthu | thuthu123 | Thủ thư: nghiệp vụ thư viện, không có lưu trữ và quản lý tài khoản |

Độc giả chỉ có thể tra cứu sách, xem gợi ý và xem phiếu mượn của chính mình. Nên đổi mật khẩu mặc định khi bàn giao (tạo tài khoản mới rồi xóa dòng cũ trong `data/users.txt`).

Admin tạo tài khoản độc giả ở menu 7 (Quản lý tài khoản): nhập tên đăng nhập, mật khẩu (tối thiểu 6 ký tự), vai trò (0 Admin, 1 Thủ thư, 2 Độc giả) và CMND liên kết với độc giả.

## 2. Menu chính

| Số | Chức năng |
|---|---|
| 1 | Quản lý sách |
| 2 | Quản lý độc giả |
| 3 | Mượn - trả sách |
| 4 | Thống kê - báo cáo |
| 5 | Gợi ý và tìm kiếm nâng cao |
| 6 | Lưu trữ và sao lưu (chỉ Admin) |
| 7 | Quản lý tài khoản (chỉ Admin) |
| 0 | Thoát |

Mỗi menu con có mục **0 - Quay lại**. Khi được hỏi một trường, nhấn Enter để giữ giá trị mặc định (ví dụ ngày hôm nay).

## 3. Quản lý sách (menu 1)
- **1. Thêm sách:** nhập ISBN (10 hoặc 13 chữ số, có chữ số kiểm tra hợp lệ; có thể có dấu gạch ngang), tên, tác giả, thể loại, năm xuất bản (1000 - 2100), số lượng (1 - 10000).
- **2. Sửa thông tin sách:** nhập ISBN, các trường để trống sẽ giữ nguyên. Không sửa được ISBN và không giảm số lượng xuống dưới số bản đang mượn.
- **3. Xóa sách:** không xóa được sách đang có bản được mượn.
- **4. Tìm sách theo ISBN.**
- **5. In danh mục theo ISBN** (duyệt cây AVL, sắp xếp theo mã).
- **6. In danh mục theo tên sách** (duyệt cây BST, sắp xếp theo tên).
- **7. Nhập danh mục từ file .txt:** mỗi dòng gồm `ISBN|Tên|Tác giả|Thể loại|Năm|Số lượng`. Dòng bắt đầu bằng `#` là chú thích; dòng sai định dạng được bỏ qua và chương trình báo số dòng bỏ qua.
- **8. Xuất danh mục ra file .txt** (mặc định `data/books_export.txt`).

## 4. Quản lý độc giả (menu 2)
- **1. Thêm độc giả:** nhập CMND (9 hoặc 12 chữ số), họ tên, email, số điện thoại, loại thẻ.
- **2. Sửa thông tin độc giả:** không sửa được CMND.
- **3. Xóa độc giả:** không xóa được độc giả đang mượn sách.
- **4. Tìm độc giả theo CMND:** hiển thị thông tin và các phiếu đang mượn.
- **5. Danh sách độc giả** (sắp xếp theo tên).
- **6. Thống kê theo loại thẻ.**

Loại thẻ:

| Loại | Số sách tối đa | Số ngày mượn tối đa |
|---|---|---|
| 0 - Thường | 3 | 14 |
| 1 - VIP | 5 | 30 |
| 2 - Cán bộ / Giảng viên | 7 | 60 |

## 5. Mượn - trả sách (menu 3)
- **1. Lập phiếu mượn:** nhập CMND, ISBN, ngày mượn (Enter để lấy hôm nay), ngày hẹn trả (Enter để tự tính theo loại thẻ). Chương trình hiển thị mã phiếu.
- **2. Trả sách:** nhập mã phiếu và ngày trả. Nếu trả muộn, chương trình hiển thị số ngày trễ và tiền phạt (5.000 VND mỗi ngày).
- **3. Xem phiếu đang mượn của độc giả.**
- **4. Danh sách toàn bộ phiếu mượn:** trạng thái gồm Đang mượn, Đã trả, QUÁ HẠN.
- **5. Xem lịch sử giao dịch** (30 giao dịch gần nhất).

Chương trình từ chối lập phiếu nếu: độc giả còn sách quá hạn; đã đạt số sách tối đa; hạn trả vượt số ngày của loại thẻ; độc giả đang mượn cùng đầu sách; sách đã hết bản.

## 6. Thống kê - báo cáo (menu 4)
1. Lượt mượn theo tháng của một năm (có biểu đồ thanh bằng ký tự `#`).
2. Lượt mượn theo thể loại.
3. Top 10 sách được mượn nhiều nhất.
4. Top 10 độc giả mượn nhiều nhất.
5. Lượt mượn của một độc giả (tổng lượt và số sách đang mượn).
6. Xuất báo cáo đầy đủ ra file `data/reports/bao_cao_YYYYMMDD.txt`.
7. Xuất CSV: `data/reports/sach_YYYYMMDD.csv` và `phieu_muon_YYYYMMDD.csv` (mở được bằng Excel, có BOM UTF-8).

## 7. Gợi ý và tìm kiếm (menu 5)
1. **Tìm theo đầu tên sách:** gõ đầu tên, ví dụ "Lập", chương trình liệt kê các sách bắt đầu bằng từ đó (không phân biệt chữ hoa thường, kể cả chữ có dấu).
2. **Gợi ý sách cùng thể loại:** nhập ISBN của một sách, nhận tối đa 10 sách cùng thể loại.
3. **Sách liên quan theo lịch sử mượn:** các sách mà cùng độc giả đã mượn với sách gốc.

## 8. Lưu trữ và sao lưu (menu 6)
1. **Lưu dữ liệu ngay.**
2. **Sao lưu theo ngày hôm nay:** tạo thư mục `data/backup/YYYY-MM-DD/` chứa các file dữ liệu.
3. **Nạp dữ liệu mẫu:** nạp `data/sample_books.txt`, `sample_readers.txt`, `sample_borrows.txt`. Nạp lại không tạo bản trùng.
4. **Xem nhật ký:** 20 thao tác gần nhất (file `data/log.txt`).

## 9. Xử lý sự cố
- **Chương trình báo file hỏng khi khởi động:** không tiếp tục để tránh ghi đè dữ liệu. Khôi phục các file `.dat` từ thư mục `data/backup/` gần nhất rồi chạy lại.
- **Tiếng Việt hiển thị lỗi trên Windows:** chạy `chcp 65001` trước khi mở chương trình.
- **Nhập sai dữ liệu:** chương trình thông báo lỗi cụ thể và giữ nguyên dữ liệu.
- **Thoát đột ngột (Ctrl+C):** dữ liệu của thao tác vừa xong đã được ghi; thao tác đang nhập dở sẽ bị hủy.
