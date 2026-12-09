# Kịch bản demo (khoảng 10 phút)

Chuẩn bị trước buổi demo:
1. Chạy `./scripts/reset_demo.sh` để xóa dữ liệu đã thử nghiệm.
2. Chạy `make` để biên dịch lại trên đúng máy sẽ demo.
3. Chạy `make test` để chắc chắn mọi kiểm thử đều đạt.
4. Mở sẵn `docs/benchmark_results.csv` và `docs/Design.md` để trả lời câu hỏi.

Các lệnh dưới đây dùng ngày hiện tại của máy. Với ngày cố định bên dưới, kết quả mượn/trả như ghi chú.

## Bước 1: Khởi động và nạp dữ liệu (1 phút)
- Chạy `./library_app`. Trả lời `y` khi được hỏi nạp dữ liệu mẫu.
- Kết quả: 50 sách, 20 độc giả, 30 phiếu mượn.
- Nói: dữ liệu được lưu ở dạng nhị phân `.dat`, lần sau mở lại sẽ tự đọc.

## Bước 2: Quản lý sách - AVL và BST (2 phút)
- Menu `1` → `5`: in danh mục theo ISBN (cây AVL, duyệt in-order).
- Menu `1` → `6`: in danh mục theo tên (cây BST, duyệt in-order).
- Menu `1` → `4`: nhập `9786040000001`, tìm ra "Nhà giả kim".
- Nói: AVL đảm bảo O(log n) nhờ tự cân bằng; BST cho ra thứ tự theo tên.

## Bước 3: Tìm kiếm tiền tố - Trie (1 phút)
- Menu `4` → `4`: gõ `nh` → hiện "Nhà giả kim".
- Gõ tiếp `to` để thấy nhiều kết quả. Enter để thoát.
- Nói: đây là CTDL tự tìm hiểu, tìm theo tiền tố O(m) thay vì quét toàn bộ.

## Bước 4: Độc giả - Bảng băm (1 phút)
- Menu `2` → `4`: nhập CMND `001201000016` → "Mai Văn Sơn", loại Giảng viên.
- Menu `2` → `6`: thống kê theo loại thẻ.
- Nói: bảng băm separate chaining, tra cứu theo CMND trung bình O(1).

## Bước 5: Mượn sách và kiểm tra ràng buộc (2 phút)
- Menu `3` → `1`: CMND `001201000014` (Khách), ISBN `9786040000040`, ngày mượn `10/12/2026`.
  - Kết quả: lập phiếu PM00031, hạn trả 17/12/2026 (Khách được mượn 7 ngày).
- Menu `3` → `1`: CMND `001201000004`, ISBN `9786040000006`, ngày `10/12/2026`.
  - Kết quả: **từ chối**, vì độc giả này có phiếu PM00005 đã quá hạn.
- Nói: ràng buộc quá hạn, số lượng tối đa theo loại thẻ, sách hết bản.

## Bước 6: Trả sách và tính phạt (1 phút)
- Menu `3` → `2`: mã `PM00011`, ngày trả `10/12/2026`.
  - Kết quả: quá hạn, tiền phạt **124.000 đ** (62 ngày × 2.000 đ).
- Nói: danh sách liên kết lưu phiếu mượn, mảng động lưu lịch sử giao dịch.

## Bước 7: Gợi ý sách - Đồ thị (1 phút)
- Menu `4` → `1` (BFS): nhập `9786040000001` → các sách cùng thể loại Văn học.
- Menu `4` → `2` (DFS): cùng sách gốc, thứ tự duyệt khác.
- Nói: đồ thị danh sách kề, cạnh nối các sách cùng thể loại.

## Bước 8: Thống kê (1 phút)
- Menu `5` → `1`: lượt mượn theo tháng.
- Menu `5` → `3`: top 10 sách mượn nhiều nhất.
- Menu `5` → `5`: xuất báo cáo ra `data/exports/report.txt`, mở file cho thầy xem.

## Bước 9: Lưu trữ và sao lưu (1 phút)
- Menu `6` → `2`: sao lưu vào `data/backup/yyyymmdd/`.
- Thoát bằng `0`, chạy lại `./library_app`: phiếu PM00031 vẫn còn, chứng minh dữ liệu được ghi xuống file.
- Nói: ghi qua file tạm rồi đổi tên, kiểm tra magic number khi đọc.

## Bước 10: Kiểm thử và hiệu năng (nếu thầy hỏi)
- Chạy `make test`: 2212 kiểm tra đạt.
- Mở `docs/benchmark_results.csv`: so sánh AVL, BST, Hash và tìm tuần tự, Trie và quét tuyến tính.

## Phương án dự phòng
- Chuẩn bị một bản sao zip của dự án trên USB và trên Google Drive.
- Quay sẵn video màn hình chạy kịch bản trên, phòng khi máy ở C106 không biên dịch được hoặc không có điện.
- Nếu máy Windows không hiển thị tiếng Việt đúng, chạy `chcp 65001` trước khi mở chương trình.
- Trước khi vào phòng, chạy lại `./scripts/reset_demo.sh` để dữ liệu sạch.
