# Thiết kế hệ thống - Quản lý thư viện

## 1. Kiến trúc module

```
main.cpp ──> menu.cpp (giao diện console)
                 │
                 ▼
           library.cpp (nghiệp vụ, điều phối CTDL)
          /     |        |         |          \
   AVLTree   BST+Trie   HashTable  LinkedList  DynamicArray  Graph
   (sách)    (tên sách) (độc giả)  (phiếu mượn) (lịch sử GD) (gợi ý)
                 │
                 ▼
          file_storage.cpp (.dat nhị phân, .txt import/export/log)
```

Các tầng: giao diện (menu) → nghiệp vụ (Library) → CTDL → lưu trữ (FileStorage). Tiện ích (utils) dùng chung.

## 2. Ánh xạ CTDL với chức năng

| # | CTDL | File | Dùng ở đâu | Vì sao chọn | Độ phức tạp chính |
|---|------|------|-----------|-------------|-------------------|
| 1 | Cây AVL | include/avl_tree.h | Lưu sách theo ISBN; tìm sách, in danh mục theo ISBN | Tự cân bằng, đảm bảo tìm/thêm/xóa luôn O(log n) | O(log n) cho mọi thao tác |
| 2 | Cây BST | include/bst.h | Chỉ mục tên sách; in danh mục theo tên (in-order) | Duyệt in-order cho ra danh sách sắp xếp theo tên | Trung bình O(log n), xấu nhất O(n) |
| 3 | Bảng băm separate chaining | include/hash_table.h | Quản lý độc giả theo CMND | Tìm theo khóa nhanh; xử lý va chạm bằng danh sách trong mỗi ô | Trung bình O(1), xấu nhất O(n) |
| 4 | Danh sách liên kết đơn | include/linked_list.h | Danh sách phiếu mượn | Thêm cuối O(1), không cần cấp phát trước | Thêm O(1); tìm/xóa O(n) |
| 5 | Mảng động | include/dynamic_array.h | Lịch sử giao dịch | Truy cập theo chỉ số O(1), ghi tuần tự nhanh | Thêm cuối trung bình O(1) (nhân đôi sức chứa) |
| 6 | Đồ thị (danh sách kề) | include/graph.h | Gợi ý sách cùng thể loại | Biểu diễn quan hệ "cùng thể loại"; BFS/DFS | BFS/DFS O(V + E) |
| 7 | Trie (tự tìm hiểu) | include/trie.h | Tìm sách theo tiền tố tên | Tìm tiền tố không cần quét toàn bộ dữ liệu | Tìm tiền tố O(m) + duyệt kết quả |
| 8 | Đọc/ghi file nhị phân | src/file_storage.cpp | Lưu toàn bộ dữ liệu | Nhanh, gọn; có magic number và kiểm tra tiêu đề | O(n) mỗi lần lưu |

Trie là CTDL tự tìm hiểu (mục 5 của đề, phương án 1). Đây là CTDL khuyến nghị trong đề.

## 3. Cấu trúc dữ liệu (struct)

```cpp
struct Date   { int year, month, day; };
struct Book   { string isbn, title, author, genre; int year, quantity, available, borrowCount; };
struct Reader { string cardId, name, email, phone; int cardType; };   // 0 SV, 1 GV, 2 Khách
struct Loan   { string loanId, cardId, isbn; Date borrowDate, dueDate, returnDate;
                bool returned; long long fine; };
struct Transaction { int type; /*0 mượn, 1 trả*/ string loanId, cardId, isbn; Date date; long long fine; };
```

## 4. Chỉ mục và đồng bộ
- Nguồn dữ liệu chính của sách là cây AVL (khóa ISBN).
- Cây BST (khóa "tên_thường|ISBN"), Trie (khóa tên thường) và đồ thị (đỉnh = ISBN) là chỉ mục dẫn xuất.
- Mỗi khi thêm/sửa/xóa sách, các chỉ mục được dựng lại từ AVL. Số đầu sách ở quy mô đồ án nên chi phí này không đáng kể.

## 5. Định dạng file

| File | Nội dung | Định dạng |
|------|----------|-----------|
| data/books.dat | Sách | Nhị phân: magic "LMS1", loại bản ghi, số bản ghi, các trường |
| data/readers.dat | Độc giả | Như trên |
| data/loans.dat | Phiếu mượn | Như trên |
| data/history.dat | Lịch sử giao dịch | Như trên |
| data/books_sample.txt | Dữ liệu mẫu sách | Văn bản: isbn\|tên\|tác giả\|thể loại\|năm\|số lượng |
| data/readers_sample.txt | Dữ liệu mẫu độc giả | Văn bản: cmnd\|họ tên\|email\|sđt\|loại thẻ |
| data/loans_sample.txt | Dữ liệu mẫu phiếu mượn | Văn bản: mã\|cmnd\|isbn\|ngày mượn\|ngày trả |
| data/log.txt | Nhật ký thao tác | Văn bản, có thời gian |
| data/backup/yyyymmdd/ | Bản sao lưu theo ngày | Bản sao các file .dat |

## 6. Quy trình ghi an toàn
1. Ghi nội dung vào file `*.dat.tmp`.
2. Đóng file, rồi đổi tên thành `*.dat` (thao tác gần như nguyên tử).
3. Khi đọc, kiểm tra magic number, loại file và số bản ghi; nếu sai thì báo lỗi và thoát.

## 7. Luồng mượn sách
1. Kiểm tra CMND tồn tại và ISBN tồn tại (Hash Table, AVL).
2. Kiểm tra độc giả không có sách quá hạn (duyệt danh sách phiếu mượn).
3. Kiểm tra chưa mượn cùng đầu sách này.
4. Kiểm tra số sách đang mượn chưa vượt giới hạn theo loại thẻ.
5. Kiểm tra còn bản trên kệ.
6. Tạo phiếu (danh sách liên kết), giảm số bản còn, tăng lượt mượn, ghi lịch sử (mảng động).

## 8. Kiểm thử
- Unit test (tests/test_structures.cpp): AVL (có so sánh ngẫu nhiên với std::map), BST, Hash, danh sách liên kết, mảng động, đồ thị, Trie, ngày tháng, tiện ích. Chạy bằng `make test`.
- Kiểm thử tích hợp: chạy luồng mượn/trả/gợi ý/thống kê/lưu-đọc lại với dữ liệu mẫu.
- Benchmark (tests/benchmark.cpp): kết quả trong docs/benchmark_results.csv.
