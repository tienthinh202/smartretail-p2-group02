# Cấu trúc chương trình (Architecture) - P2 Customer Journey Analyzer

Tài liệu này mô tả chương trình được chia thành những phần nào, mỗi phần gồm các hàm nào và các hàm gọi nhau ra sao. Chi tiết từng hàm (flowchart và mã giả) nằm trong `docs/flowcharts`.

## 1. Chương trình làm gì và chạy thế nào

Chương trình đọc dữ liệu sản phẩm và các sự kiện hành vi của khách trong một thư mục dữ liệu, gom sự kiện theo từng phiên (session), tính các số liệu tổng hợp rồi in báo cáo. Có thể xuất bảng phiên ra tệp CSV.

Cách chạy: 

```
p2 <data_folder> [--export <file.csv>]
```

- `<data_folder>`: thư mục dữ liệu, cần có `products.csv` và `customer_events.csv`. Chương trình không đọc `identity_links.csv`.
- `--export <file.csv>`: tùy chọn, xuất bảng phiên ra tệp CSV.

Biên dịch: `g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p2`.

## 2. Cấu trúc thư mục

| Thư mục / tệp | Nội dung |
| --- | --- |
| `src/main.cpp` | Toàn bộ mã nguồn, chia thành các vùng theo task |
| `data/` | Dữ liệu mẫu và dữ liệu biên (ví dụ `data/full`, `data/edge/empty`) |
| `docs/flowcharts/` | Thiết kế chung, flowchart và mã giả của từng nhóm hàm |
| `docs/architecture.md` | Tài liệu này |
| `tests/` | Các trường hợp kiểm thử |
| `README.md` | Giới thiệu chung |

Toàn bộ chương trình nằm trong một tệp `src/main.cpp`. Khai báo (prototype) của mọi hàm đặt ngay sau các struct ở đầu tệp, nên hàm nào cũng gọi được hàm khác dù hàm đó được viết ở phía dưới.

## 3. Các phần của chương trình

Chương trình chia thành 5 phần, mỗi phần lo một việc.

| Phần | Việc chính | Hàm |
| --- | --- | --- |
| Điều phối | Nhận tham số dòng lệnh và gọi lần lượt các phần còn lại | `main` |
| Đọc và kiểm tra dữ liệu | Tách dòng CSV, loại dòng sai số cột hoặc trùng `product_id`, kiểm tra từng sự kiện, đổi giờ HH:MM thành số phút | `splitCsv`, `containsProduct`, `loadProducts`, `toMinutes`, `isValidEvent`, `checkEventLine`, `loadEvents` |
| Tra cứu sản phẩm | Sắp xếp sản phẩm theo `id` và tìm theo `id` bằng tìm nhị phân đệ quy | `sortProducts`, `binarySearch`, `findProduct` |
| Tổng hợp số liệu | Gom sự kiện theo phiên, tính thời gian lưu lại, tính tổng hợp và mức quan tâm theo sản phẩm, sắp xếp mức quan tâm | `findOrCreateSession`, `applyEvent`, `dwellTime`, `averageDwell`, `percent`, `computeTotals`, `findOrCreateInterest`, `addInterest`, `comesBefore`, `sortInterest` |
| Xuất kết quả | In bảng phiên, số liệu tổng hợp, chi tiết từng phiên, mức quan tâm và ghép thành báo cáo; xuất CSV | `printSessionTable`, `printTotals`, `joinList`, `printSessionDetail`, `explainInterest`, `printInterest`, `printReport`, `exportCsv`, `isInputFile` |

## 4. Cấu trúc dữ liệu

Bốn struct dùng chung, khai báo ở đầu `src/main.cpp`.

| Struct | Dùng để làm gì |
| --- | --- |
| `Product` | Một sản phẩm đọc từ `products.csv`: `id`, tên, loại, thương hiệu, giá, điểm đánh giá (đều lưu dạng chuỗi) |
| `Session` | Một phiên của khách: mã phiên, thời điểm vào và ra (tính bằng phút, `-1` nếu chưa thấy), số lượt xem, chọn, trả lại, mua và danh sách sản phẩm tương ứng |
| `Interest` | Mức quan tâm của một sản phẩm: mã sản phẩm, số lượt xem, chọn, trả lại, mua và điểm `score` |
| `Totals` | Số liệu tổng hợp của toàn bộ dữ liệu: tổng các loại lượt, số `buyers`, số phiên và các tỉ lệ `viewToPick`, `pickToPurchase`, `conversion` |

## 5. Hàm gọi hàm

Đây là thiết kế đích của chương trình. Các lời gọi trong `main` được thêm dần khi từng task hoàn thành. 

```
main
├── loadProducts
│   ├── splitCsv
│   └── containsProduct      (bỏ product_id trùng)
├── sortProducts
├── loadEvents
│   ├── splitCsv
│   ├── checkEventLine
│   │   ├── isValidEvent
│   │   ├── toMinutes
│   │   └── findProduct
│   │       └── binarySearch      (đệ quy)
│   ├── findOrCreateSession
│   ├── applyEvent
│   └── addInterest
│       └── findOrCreateInterest
├── computeTotals
│   └── percent
├── averageDwell
│   └── dwellTime
├── sortInterest
│   └── comesBefore
├── printReport
│   ├── printSessionTable
│   │   └── dwellTime
│   ├── printTotals
│   ├── printSessionDetail
│   │   └── joinList
│   └── printInterest
│       ├── explainInterest
│       └── findProduct
├── isInputFile                   (chỉ khi có --export, trước khi đọc dữ liệu)
└── exportCsv                     (chỉ khi có --export)
    └── dwellTime
```

## 6. Luồng chạy từ đầu đến cuối

1. `main` kiểm tra tham số dòng lệnh. Thiếu thư mục dữ liệu thì in cách dùng và thoát.
2. `loadProducts` đọc `products.csv`. Dòng sai số cột hoặc trùng `product_id` bị bỏ qua kèm cảnh báo.
3. `sortProducts` sắp xếp danh sách sản phẩm theo `id`, để các bước sau tìm bằng `findProduct` (tìm nhị phân chỉ đúng trên danh sách đã sắp xếp).
4. `loadEvents` đọc `customer_events.csv`, kiểm tra từng sự kiện, cập nhật phiên (`Session`) và mức quan tâm (`Interest`).
5. `computeTotals` và `averageDwell` tính các số liệu tổng hợp.
6. `sortInterest` sắp xếp sản phẩm theo mức quan tâm.
7. `printReport` in toàn bộ báo cáo.
8. Nếu có `--export`, `exportCsv` ghi bảng phiên ra tệp.

## 7. Quyết định thiết kế

- **Một tệp nguồn, chia vùng theo task:** mỗi người chỉ viết trong vùng của mình, giảm xung đột khi gộp code.
- **Prototype đặt ở đầu tệp:** các hàm gọi nhau tự do, không phụ thuộc thứ tự viết.
- **Hàm nhỏ, mỗi hàm một việc:** dễ vẽ flowchart, dễ kiểm tra và dễ review theo từng task.
- **Sắp xếp một lần rồi tìm nhị phân:** `findProduct` được gọi nhiều lần khi đọc sự kiện, nên sắp xếp một lần ở `main` rồi tìm nhanh bằng `binarySearch`.
- **Tên struct, tên hàm và tham số thống nhất:** flowchart và mã giả dùng đúng tên trong code.

## 8. Tài liệu chi tiết

Flowchart, mã giả và thiết kế chung của từng nhóm hàm nằm trong thư mục [`docs/flowcharts/`](flowcharts/). Bắt đầu từ [`00-thiet-ke-chung.md`](flowcharts/00-thiet-ke-chung.md).

## 9. Khai báo AI

Tài liệu này được soạn với sự hỗ trợ của Claude (Anthropic) từ thiết kế chung của nhóm; người làm đã đối chiếu với code và tài liệu trong `docs/flowcharts/`.