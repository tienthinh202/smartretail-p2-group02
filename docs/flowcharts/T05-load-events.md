# T05 – isValidEvent + checkEventLine + loadEvents

Người làm: Triển. Reviewer: Yến.

Input: tệp `customer_events.csv` (cột `session_id,timestamp,event,product_id`) và danh sách sản phẩm đã sắp xếp theo `id`. Output: `vector<Session>`, mỗi phiên gom đủ sự kiện của một `session_id` dù các dòng xen kẽ nhau (TC02). `vector<Interest>` lưu số lượt tương tác và điểm quan tâm theo từng `product_id`. Dòng sai in cảnh báo ra `cerr` kèm số dòng rồi bỏ qua (TC04); thiếu tệp thì báo lỗi và `main` trả `1`.

Kiểm tra mỗi dòng theo thứ tự: đủ 4 cột, có `session_id`, sự kiện là một trong 6 loại, giờ hợp lệ (`toMinutes` của T02), `ENTER`/`EXIT` không cần sản phẩm, các sự kiện còn lại phải có `product_id` có trong `products.csv` (`findProduct` của T04, tìm nhị phân nên `main` gọi `sortProducts` trước).

Bẫy dữ liệu trong `data/full/customer_events.csv`: dòng 787 `SCAN` (sự kiện lạ), dòng 788 `P999` (mã không có), dòng 789 `25:61` (giờ sai), dòng 790 `PICK` với sản phẩm `-`. Cả 4 dòng bị bỏ qua kèm cảnh báo. Dòng trống bị bỏ qua, không cảnh báo. `data/edge/empty` chỉ có header nên ra 0 phiên, không lỗi.

Với mỗi dòng hợp lệ, `loadEvents` gọi `applyEvent` (T06) để cập nhật phiên, sau đó gọi `addInterest(interests, fields[3], fields[2])` (T09). `fields[3]` là mã sản phẩm và `fields[2]` là loại sự kiện. `addInterest` cập nhật điểm cho `VIEW`, `PICK`, `RETURN` và `PURCHASE`. Hàm bỏ qua `ENTER` và `EXIT` để tránh tạo bản ghi cho mã `-`.

Flowchart `main` mới nhất (sau T05) nằm ở cuối tệp này.

## isValidEvent

```cpp
bool isValidEvent(const string& ev)
```

![Flowchart isValidEvent](T05-isValidEvent.drawio.png)

Pseudocode:

```
FUNCTION isValidEvent(ev)
    IF ev == "ENTER" || ev == "VIEW" || ev == "PICK" || ev == "RETURN" || ev == "PURCHASE" || ev == "EXIT" THEN
        RETURN true
    END IF
    RETURN false
END FUNCTION
```

## checkEventLine

```cpp
bool checkEventLine(const vector<string>& f, const vector<Product>& products, int& minutes, string& error)
```

![Flowchart checkEventLine](T05-checkEventLine.drawio.png)

Pseudocode:

```
FUNCTION checkEventLine(f, products, minutes, error)
    IF f.size() != 4 THEN
        error = "expected 4 columns"
        RETURN false
    END IF
    IF f[0] == "" THEN
        error = "missing session_id"
        RETURN false
    END IF
    IF !isValidEvent(f[2]) THEN
        error = "unknown event " + f[2]
        RETURN false
    END IF
    IF !toMinutes(f[1], minutes, error) THEN
        RETURN false
    END IF
    IF f[2] == "ENTER" || f[2] == "EXIT" THEN
        RETURN true
    END IF
    IF f[3] == "" || f[3] == "-" THEN
        error = "missing product_id for " + f[2]
        RETURN false
    END IF
    IF findProduct(products, f[3]) == -1 THEN
        error = "unknown product_id " + f[3]
        RETURN false
    END IF
    RETURN true
END FUNCTION
```

## loadEvents

```cpp
bool loadEvents(const string& path, const vector<Product>& products, vector<Session>& sessions, vector<Interest>& interests)
```

![Flowchart loadEvents](T05-loadEvents.drawio.png)

Pseudocode:

```
FUNCTION loadEvents(path, products, sessions, interests)
    ifstream fin(path)
    IF !fin THEN
        IO cerr << "Error: cannot open " << path
        RETURN false
    END IF
    IO getline(fin, line)   // skip header
    lineNo = 1
    WHILE getline(fin, line) DO
        lineNo = lineNo + 1
        IF line != "" && line != "\r" THEN
            CALL fields = splitCsv(line)
            minutes = -1
            error = ""
            IF !checkEventLine(fields, products, minutes, error) THEN
                IO cerr << "Warning: customer_events.csv line "
                   << lineNo << ": " << error << " -> skipped"
            ELSE
                CALL idx = findOrCreateSession(sessions, fields[0])
                CALL applyEvent(sessions[idx], fields[2], minutes, fields[3])
                CALL addInterest(interests, fields[3], fields[2])
            END IF
        END IF
    END WHILE
    RETURN true
END FUNCTION
```

## main

```cpp
int main(int argc, char* argv[])
```

![Flowchart main](T05-main.drawio.png)

Pseudocode:

```
FUNCTION main(argc, argv)
    IF argc < 2 THEN
        IO cerr << "Usage: p2 <data_folder> [--export <file.csv>]"
        RETURN 1
    END IF
    folder = argv[1]
    CALL ok = loadProducts(folder + "/products.csv", products)
    IF !ok THEN
        RETURN 1
    END IF
    CALL sortProducts(products)
    CALL ok = loadEvents(folder + "/customer_events.csv", products, sessions, interests)
    IF !ok THEN
        RETURN 1
    END IF
    RETURN 0
END FUNCTION
```
