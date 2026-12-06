# T07 – dwellTime + averageDwell

Người làm: Kiên. Reviewer: Trâm.

Input: `dwellTime` nhận một `Session`; `averageDwell` nhận `vector<Session>` do `loadEvents` (T05) dựng bằng `findOrCreateSession` và `applyEvent` (T06). Output: `dwellTime` trả về số phút khách ở lại (`exit - enter`), hoặc `-1` nếu không tính được. `averageDwell` trả về thời gian ở lại trung bình (phút, kiểu `double`) của các phiên tính được, ghi số phiên bị loại vào `excluded`, và trả về `-1.0` nếu không có phiên nào hợp lệ.

Liên kết với T06: `enter` và `exit` do `applyEvent` ghi từ sự kiện `ENTER` và `EXIT`, và mặc định là `-1` khi `findOrCreateSession` tạo phiên mới (T07 dùng đúng giá trị `-1` này để biết sự kiện chưa xuất hiện). Nếu một phiên có nhiều `ENTER` (hoặc `EXIT`) thì `applyEvent` giữ lần sau cùng, và `dwellTime` dùng giá trị đó. Thời gian từ `toMinutes` (T02) nằm trong khoảng 0 đến 1439 nên `-1` không bao giờ trùng với một thời gian thật. `applyEvent` ghi theo loại sự kiện chứ không theo thứ tự dòng, nên dòng `EXIT` đứng trước dòng `ENTER` trong file vẫn cho kết quả đúng nếu giờ hợp lệ.

Điều kiện: `dwellTime` trả về `-1` khi phiên thiếu `ENTER` hoặc `EXIT` (`enter` hoặc `exit` còn bằng `-1`), hoặc khi `EXIT` xảy ra trước `ENTER` (`exit < enter`; T02 không kiểm tra điều này). `exit == enter` là hợp lệ và cho 0 phút. Trong `averageDwell`, phiên có `dwellTime` bằng `-1` không đưa vào tổng và được đếm vào `excluded`. `excluded` được đặt lại về 0 ở mỗi lần gọi, và danh sách rỗng cho `excluded = 0` và kết quả `-1.0`. Giá trị trung bình không làm tròn. `dwellTime` cũng được `printSessionTable` (T11) và `exportCsv` (T13) gọi.

## dwellTime

```cpp
int dwellTime(const Session& s)
```

![Flowchart dwellTime](T07-dwellTime.drawio.png)

Pseudocode:

```
FUNCTION dwellTime(s)
    IF s.enter == -1 || s.exit == -1 THEN
        RETURN -1
    END IF
    IF s.exit < s.enter THEN
        RETURN -1
    END IF
    RETURN s.exit - s.enter
END FUNCTION
```

## averageDwell

```cpp
double averageDwell(const vector<Session>& sessions, int& excluded)
```

![Flowchart averageDwell](T07-averageDwell.drawio.png)

Pseudocode:

```
FUNCTION averageDwell(sessions, excluded)
    sum = 0
    count = 0
    excluded = 0
    i = 0
    WHILE i < (int)sessions.size() DO
        CALL d = dwellTime(sessions[i])
        IF d == -1 THEN
            excluded = excluded + 1
        ELSE
            sum = sum + d
            count = count + 1
        END IF
        i = i + 1
    END WHILE
    IF count == 0 THEN
        RETURN -1.0
    END IF
    RETURN (double)sum / count
END FUNCTION
```
