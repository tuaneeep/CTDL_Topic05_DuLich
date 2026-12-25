# Topic 05 – Quản lý tuyến tham quan và địa điểm du lịch

Bài tập lớn Cấu trúc dữ liệu và giải thuật, viết bằng C++17. Chương trình console quản lý đồ thị vô hướng có trọng số bằng danh sách kề, hỗ trợ duyệt, tìm kiếm, xếp hạng và tìm đường.

## Chức năng

- Thêm, xóa, hiển thị địa điểm và tuyến hai chiều.
- Kiểm tra mã trùng, tuyến trùng, địa điểm không tồn tại và trọng số âm.
- Tìm địa điểm theo mã trong các hàm xử lý và theo tên qua menu.
- BFS bằng hàng đợi, DFS bằng ngăn xếp tự cài đặt.
- Kiểm tra khả năng đi đến và liệt kê thành phần liên thông.
- Selection Sort giảm dần theo đánh giá, lấy top K địa điểm.
- Dijkstra theo khoảng cách hoặc thời gian.
- Lưu, đọc đồ thị từ tệp văn bản và nạp dữ liệu mẫu.

Lịch trình nhiều điểm là hướng phát triển, hiện chưa có trong phiên bản này.

## Cấu trúc thư mục

~~~text
include/       Header cấu trúc dữ liệu và khai báo hàm
src/           Mã nguồn C++
  main.cpp     Menu và nhập xuất
  graph.cpp    Quản lý đỉnh, cạnh, bộ nhớ
  traversal.cpp  BFS, DFS, liên thông, Dijkstra
  search_sort.cpp  Tìm kiếm và Selection Sort
  file_io.cpp  Lưu và đọc tệp
diagrams/      6 sơ đồ đồ thị, danh sách kề và lưu đồ thuật toán
screenshots/   19 ảnh minh chứng kiểm thử
report.tex     Báo cáo LaTeX
~~~

## Biên dịch và chạy

Cần trình biên dịch hỗ trợ C++17, chẳng hạn g++. Mở PowerShell tại thư mục gốc project:

~~~powershell
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/graph.cpp src/traversal.cpp src/search_sort.cpp src/file_io.cpp -I include -o app.exe
.\app.exe
~~~

Trên Linux hoặc macOS:

~~~bash
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/graph.cpp src/traversal.cpp src/search_sort.cpp src/file_io.cpp -I include -o app
./app
~~~

Nếu không nhận lệnh g++, hãy cài trình biên dịch C++ và kiểm tra bằng g++ --version.

## Hướng dẫn sử dụng

Chọn số trong menu rồi nhấn Enter. Mỗi thao tác nhập một giá trị trên một dòng.

| Số | Chức năng |
|---:|---|
| 1 | Thêm địa điểm |
| 2 | Xóa địa điểm |
| 3 | Thêm tuyến |
| 4 | Xóa tuyến |
| 5 | Hiển thị đồ thị |
| 6 | Tìm theo tên |
| 7 | Top địa điểm theo đánh giá |
| 8 | BFS |
| 9 | DFS |
| 10 | Kiểm tra khả năng đi đến |
| 11 | Thành phần liên thông |
| 12 | Dijkstra |
| 13 | Lưu dữ liệu |
| 14 | Đọc dữ liệu |
| 15 | Nạp dữ liệu mẫu |
| 0 | Thoát |

### Ví dụ nhanh

Chọn 15 rồi 5 để xem bốn địa điểm mẫu. DD01 nối DD02 với 2.5 km và 10 phút. DD02 nối DD03 với 1.8 km và 8 phút. DD04 cô lập.

Chọn 8 hoặc 9, nhập DD01 để duyệt. Chọn 12, nhập DD01, DD03 và 0 để tìm đường theo khoảng cách. Kết quả là DD01 → DD02 → DD03, tổng 4.30 km. Chọn 1 ở bước tiêu chí để tối ưu thời gian.

Chọn 13 để lưu vào du_lieu_du_lich.txt trong thư mục làm việc. Chọn 14 để đọc lại. Chọn 15 sẽ thay đồ thị hiện tại bằng dữ liệu mẫu.

## Mô hình và thuật toán

DiaDiem lưu mã, tên, loại và điểm đánh giá. NodeKe lưu chỉ số đỉnh kề, khoảng cách, thời gian và con trỏ tiếp theo. DoThi chứa mảng địa điểm, các đầu danh sách kề và số đỉnh. Giới hạn hiện tại là 100 địa điểm.

Mỗi cạnh vô hướng được lưu ở hai danh sách kề. Khi xóa đỉnh, chương trình xóa các nút liên quan và cập nhật chỉ số.

| Thuật toán | Thời gian |
|---|---|
| Tìm mã | O(V) |
| BFS, DFS, thành phần liên thông | O(V + E) |
| Selection Sort | O(n²) |
| Dijkstra dùng quét mảng | O(V² + E) |

V là số đỉnh, E là số cạnh, n là số phần tử sắp xếp.

## Kiểm thử

Ảnh trong screenshots/ minh họa menu, đồ thị mẫu, BFS/DFS, liên thông, Dijkstra, tìm kiếm, xếp hạng, thêm/xóa và xử lý dữ liệu sai. Ảnh 19 ghi nhận thông báo lưu/đọc thành công. Có thể kiểm tra khôi phục bằng cách lưu, thay đổi đồ thị trong bộ nhớ rồi đọc lại và so sánh.

Nên thử thêm mã không tồn tại, tuyến trùng, trọng số âm và đường đi giữa DD01 với DD04.

## Báo cáo

Mở report.tex bằng XeLaTeX trên Overleaf. Giữ diagrams/ và screenshots/ cùng cấp với report.tex. Tải logo_hust.png vào thư mục gốc nếu muốn hiển thị logo trên bìa. Biên dịch lại để cập nhật mục lục và danh mục hình, bảng.

## Phân công

| Thành viên | MSSV | Phụ trách |
|---|---|---|
| Đỗ Hữu Tuấn | 20232600 | Cấu trúc đồ thị, quản lý đỉnh/cạnh, tổng hợp |
| Nguyễn Thị Nhàn | 20232591 | Queue, Stack, BFS, DFS, liên thông |
| Đỗ Nguyễn Mai Linh | 202411953 | Tìm kiếm, Selection Sort, xếp hạng |
| Nguyễn Anh Thư | 202412008 | Menu, dữ liệu mẫu, kiểm thử và ảnh |
