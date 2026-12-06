# T13 – exportCsv + isInputFile (phần mở rộng `--export`)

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
- Tên tệp sau `--export` là chuỗi rỗng (`--export ""`): in cách dùng, trả `1`.
- Tệp xuất trùng với tệp đầu vào: `main` gọi `isInputFile(folder, exportPath)`. Nếu hàm trả `true` thì in `Error: --export must not overwrite an input file: <path>` ra `cerr`, trả `1`, không đọc dữ liệu và không ghi gì. `isInputFile` chặn theo 2 cách:
  1. **Theo tên tệp**, ở bất kỳ thư mục nào: lấy phần sau dấu `/` hoặc `\` cuối cùng, bỏ dấu `.` và dấu cách ở cuối tên, đổi chữ hoa thành chữ thường, rồi so với `products.csv`, `customer_events.csv`, `identity_links.csv`. Lý do: Windows không phân biệt chữ hoa/thường và tự bỏ dấu `.`/dấu cách ở cuối tên, nên `PRODUCTS.CSV`, `Products.Csv`, `products.csv.` đều là cùng một tệp `products.csv`.
  2. **Theo tệp thật**: `filesystem::equivalent` kiểm tra đường dẫn xuất có trỏ tới đúng tệp `products.csv` hoặc `customer_events.csv` của thư mục dữ liệu không, kể cả khi viết bằng tên khác (tên ngắn 8.3 kiểu `PRODUC~1.CSV`, hard link, symlink). Khi tệp xuất chưa tồn tại, hàm này trả `false` và không báo lỗi (dùng `error_code`).
- Không mở được tệp để ghi (ví dụ thư mục không tồn tại): `exportCsv` in `Error: cannot write <path>` ra `cerr` và trả `false`, khi đó `main` trả `1`. Báo cáo trên `cout` đã in xong trước đó.
- Ghi tệp bị lỗi giữa chừng (ví dụ ổ đĩa đầy): sau vòng lặp, `exportCsv` gọi `fout.close()` rồi kiểm tra `fout.fail()`. Nếu có lỗi thì in `Error: failed while writing <path>` và trả `false`, `main` trả `1`.

Các trường hợp chuỗi rỗng, trùng tệp đầu vào (kể cả viết hoa, dấu `.` ở cuối, tên khác của cùng tệp) và phần kiểm tra `fout` sau khi ghi được thêm theo 2 lần review của Kiên ở PR #28.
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
    fout.close()
    IF fout.fail() THEN
        IO cerr << "Error: failed while writing " << path
        RETURN false
    END IF
    RETURN true
END FUNCTION
```

## isInputFile

```cpp
bool isInputFile(const string& folder, const string& exportPath)
```

![Flowchart isInputFile](T13-isInputFile.drawio.png)

Pseudocode:

```text
FUNCTION isInputFile(folder, exportPath)
    name = exportPath.substr(exportPath.find_last_of("/\\") + 1)
    WHILE name != "" && (name[name.length() - 1] == '.' || name[name.length() - 1] == ' ') DO
        name = name.substr(0, name.length() - 1)
    END WHILE
    i = 0
    WHILE i < (int)name.length() DO
        IF name[i] >= 'A' && name[i] <= 'Z' THEN
            name[i] = name[i] - 'A' + 'a'
        END IF
        i = i + 1
    END WHILE
    IF name == "products.csv" || name == "customer_events.csv" || name == "identity_links.csv" THEN
        RETURN true
    END IF
    error_code ec
    IF filesystem::equivalent(exportPath, folder + "/products.csv", ec) THEN
        RETURN true
    END IF
    IF filesystem::equivalent(exportPath, folder + "/customer_events.csv", ec) THEN
        RETURN true
    END IF
    RETURN false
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
        IF argc != 4 || argv[2] != "--export" || argv[3] == "" THEN
            IO cerr << "Usage: p2 <data_folder> [--export <file.csv>]"
            RETURN 1
        END IF
        exportPath = argv[3]
        IF isInputFile(folder, exportPath) THEN
            IO cerr << "Error: --export must not overwrite an input file: " << exportPath
            RETURN 1
        END IF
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
