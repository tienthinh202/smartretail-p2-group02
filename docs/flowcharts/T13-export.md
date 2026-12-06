# T13 – exportCsv (phần mở rộng `--export`)

Người làm: Triển. Reviewer: Kiên.

Lệnh `p2 <data_folder> --export <file.csv>` in báo cáo như bình thường, sau đó ghi bảng phiên ra tệp CSV. Header của tệp: `session_id,dwell_min,view,pick,return,purchase`. Mỗi phiên là một dòng, theo đúng thứ tự trong bảng phiên của báo cáo. Phiên có thời gian ở lại là `n/a` (thiếu `ENTER` hoặc `EXIT`, hoặc `EXIT` trước `ENTER`) thì để trống cột `dwell_min`. Phiên có `ENTER` và `EXIT` cùng một phút thì ghi `0`, không để trống.

Ví dụ với `data/sample`:

```text
session_id,dwell_min,view,pick,return,purchase
ANON-8821,15,3,2,1,1
ANON-8822,11,2,0,0,0
ANON-8823,13,1,1,0,1
ANON-8824,8,1,0,0,0
```

Thời gian ở lại lấy từ `dwellTime` (T07), nên tệp CSV và bảng phiên luôn khớp nhau. `exportCsv` không tự tính lại.

Xử lý tham số trong `main`:

- Không có thư mục dữ liệu: in cách dùng ra `cerr`, trả `1` (như trước T13).
- Có thêm tham số mà không đúng dạng `--export <file.csv>` (thiếu tên tệp, sai tên tùy chọn, thừa tham số): in cách dùng, trả `1`. Việc kiểm tra này làm trước khi đọc dữ liệu.
- Không mở được tệp để ghi (ví dụ thư mục không tồn tại): `exportCsv` in `Error: cannot write <path>` ra `cerr` và trả `false`, khi đó `main` trả `1`. Báo cáo trên `cout` đã in xong trước đó.
- Không có `--export`: chương trình chạy y như trước, không tạo tệp nào. Báo cáo trên `cout` giống hệt dù có hay không có `--export`.

Tệp CSV chỉ chứa mã phiên ẩn danh và các số đếm, không dùng `identity_links.csv`.

## exportCsv

```cpp
bool exportCsv(const string& path, const vector<Session>& sessions)
```

![Flowchart exportCsv](T13-exportCsv.drawio.png)

Pseudocode:

```text
FUNCTION exportCsv(path, sessions)
    ofstream fout(path)
    IF !fout THEN
        IO cerr << "Error: cannot write " << path
        RETURN false
    END IF
    IO fout << "session_id,dwell_min,view,pick,return,purchase"
    i = 0
    WHILE i < (int)sessions.size() DO
        CALL dwell = dwellTime(sessions[i])
        IO fout << sessions[i].id << ","
        IF dwell != -1 THEN
            IO fout << dwell
        END IF
        IO fout << "," << views << "," << picks << "," << returns << "," << purchases
        i = i + 1
    END WHILE
    RETURN true
END FUNCTION
```

## main (sau T13)

```cpp
int main(int argc, char* argv[])
```

![Flowchart main](T13-main.drawio.png)

Pseudocode:

```text
FUNCTION main(argc, argv)
    IF argc < 2 THEN
        IO cerr << "Usage: p2 <data_folder> [--export <file.csv>]"
        RETURN 1
    END IF
    folder = argv[1]
    exportPath = ""
    IF argc > 2 THEN
        IF argc != 4 || argv[2] != "--export" THEN
            IO cerr << "Usage: p2 <data_folder> [--export <file.csv>]"
            RETURN 1
        END IF
        exportPath = argv[3]
    END IF
    CALL ok = loadProducts(folder + "/products.csv", products)
    IF !ok THEN
        RETURN 1
    END IF
    CALL sortProducts(products)
    CALL ok = loadEvents(folder + "/customer_events.csv", products, sessions, interests)
    IF !ok THEN
        RETURN 1
    END IF
    CALL computeTotals(sessions, totals)
    CALL avg = averageDwell(sessions, excluded)
    CALL sortInterest(interests)
    CALL printReport(sessions, totals, avg, excluded, interests, products)
    IF exportPath != "" THEN
        CALL ok = exportCsv(exportPath, sessions)
        IF !ok THEN
            RETURN 1
        END IF
    END IF
    RETURN 0
END FUNCTION
```
