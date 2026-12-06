# T09 – findOrCreateInterest + addInterest

Người làm: Kiên. Reviewer: Yến.

Input: `vector<Interest>` (mỗi sản phẩm một dòng điểm), mã sản phẩm `pid` và loại sự kiện `ev` của một dòng đã hợp lệ trong `customer_events.csv`. Output: `findOrCreateInterest` trả về vị trí (index) của dòng điểm của sản phẩm `pid`; nếu chưa có thì thêm một `Interest` mới (các số đếm và `score` bằng 0) vào cuối danh sách rồi trả về index của nó. `addInterest` tăng bộ đếm tương ứng của sản phẩm và cộng điểm vào `score` theo đề bài.

| `ev`       | Bộ đếm tăng 1 | Điểm cộng vào `score` |
| ---------- | ------------- | --------------------- |
| `VIEW`     | `views`       | +1                    |
| `PICK`     | `picks`       | +3                    |
| `RETURN`   | `returns`     | −1                    |
| `PURCHASE` | `purchases`   | +5                    |

Điều kiện: `ENTER` và `EXIT` không có sản phẩm (cột product là `-`) nên `addInterest` không làm gì và không tạo dòng cho `-`; loại sự kiện lạ cũng không làm gì. Nhờ vậy `loadEvents` (T05) có thể gọi `addInterest` cho mọi dòng hợp lệ, giống cách gọi `applyEvent` (T06). `score` luôn bằng `views * 1 + picks * 3 - returns * 1 + purchases * 5` và có thể âm (ví dụ sản phẩm chỉ có `RETURN`). Danh sách giữ thứ tự sản phẩm xuất hiện lần đầu; việc xếp theo điểm giảm dần, bằng điểm thì theo `product_id` tăng dần là của T10 (`sortInterest`). Hàm không kiểm tra `pid` có trong `products.csv` vì T05 đã kiểm tra. `printInterest` và `explainInterest` (T12) đọc các trường `views`, `picks`, `returns`, `purchases`, `score` do hàm này ghi.

## findOrCreateInterest

```cpp
int findOrCreateInterest(vector<Interest>& interests, const string& pid)
```

![Flowchart findOrCreateInterest](T09-findOrCreateInterest.drawio.png)

Pseudocode:

```
FUNCTION findOrCreateInterest(interests, pid)
    i = 0
    WHILE i < (int)interests.size() DO
        IF interests[i].productId == pid THEN
            RETURN i
        END IF
        i = i + 1
    END WHILE
    Interest it                // giá trị mặc định
    it.productId = pid
    interests.push_back(it)
    RETURN (int)interests.size() - 1
END FUNCTION
```

## addInterest

```cpp
void addInterest(vector<Interest>& interests, const string& pid, const string& ev)
```

![Flowchart addInterest](T09-addInterest.drawio.png)

Pseudocode:

```
FUNCTION addInterest(interests, pid, ev)
    IF ev != "VIEW" && ev != "PICK" && ev != "RETURN" && ev != "PURCHASE" THEN
        RETURN
    END IF
    CALL idx = findOrCreateInterest(interests, pid)
    IF ev == "VIEW" THEN
        interests[idx].views = interests[idx].views + 1
        interests[idx].score = interests[idx].score + 1
    ELSE IF ev == "PICK" THEN
        interests[idx].picks = interests[idx].picks + 1
        interests[idx].score = interests[idx].score + 3
    ELSE IF ev == "RETURN" THEN
        interests[idx].returns = interests[idx].returns + 1
        interests[idx].score = interests[idx].score - 1
    ELSE IF ev == "PURCHASE" THEN
        interests[idx].purchases = interests[idx].purchases + 1
        interests[idx].score = interests[idx].score + 5
    END IF
END FUNCTION
```
