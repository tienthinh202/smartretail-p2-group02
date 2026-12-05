# T12 – joinList + printSessionDetail + explainInterest + printInterest + printReport

Người làm: Trâm. Reviewer: Yến.

Input: danh sách phiên (`vector<Session>`), danh sách mức quan tâm (`vector<Interest>`) và danh sách sản phẩm đã sắp xếp (`vector<Product>`). Output: in ra `cout` chi tiết từng phiên và bảng điểm quan tâm; `printReport` ghép cả báo cáo theo thứ tự bảng phiên, số liệu tổng, chi tiết phiên, điểm quan tâm.

Điều kiện: `printInterest` giả định danh sách đã được `sortInterest` sắp xếp giảm dần theo điểm, nên phần tử đầu là sản phẩm quan tâm nhất. Tên sản phẩm lấy bằng `findProduct`. Mã không có trong danh sách sản phẩm thì in `-` thay cho tên. Danh sách sản phẩm của một phiên rỗng thì in `-`, bảng điểm rỗng thì in `No interest data`. `printReport` gọi `printSessionTable` và `printTotals` của T11.

Ghi chú: các khoảng trắng căn lề trong chuỗi in ra được rút gọn trong flowchart và mã giả.

## joinList

```cpp
string joinList(const vector<string>& list)
```

![Flowchart joinList](T12-joinList.drawio.png)

Pseudocode:

```
FUNCTION joinList(list)
    IF list.empty() THEN
        RETURN "-"
    END IF
    result = list[0]
    i = 1
    WHILE i < (int)list.size() DO
        result = result + ", " + list[i]
        i = i + 1
    END WHILE
    RETURN result
END FUNCTION
```

## printSessionDetail

```cpp
void printSessionDetail(const vector<Session>& sessions)
```

![Flowchart printSessionDetail](T12-printSessionDetail.drawio.png)

Pseudocode:

```
FUNCTION printSessionDetail(sessions)
    IO cout << "Session detail"
    i = 0
    WHILE i < (int)sessions.size() DO
        IO cout << "Session " << sessions[i].id
        CALL IO cout << "Viewed: " << joinList(sessions[i].viewed)
        CALL IO cout << "Picked: " << joinList(sessions[i].picked)
        CALL IO cout << "Returned: " << joinList(sessions[i].returned)
        CALL IO cout << "Bought: " << joinList(sessions[i].bought)
        i = i + 1
    END WHILE
END FUNCTION
```

## explainInterest

```cpp
string explainInterest(const Interest& it)
```

![Flowchart explainInterest](T12-explainInterest.drawio.png)

Pseudocode:

```
FUNCTION explainInterest(it)
    text = to_string(it.views) + " view x1 + "
         + to_string(it.picks) + " pick x3 - "
         + to_string(it.returns) + " return x1 + "
         + to_string(it.purchases) + " purchase x5 = "
         + to_string(it.score)
    RETURN text
END FUNCTION
```

## printInterest

```cpp
void printInterest(const vector<Interest>& interests, const vector<Product>& products)
```

![Flowchart printInterest](T12-printInterest.drawio.png)

Pseudocode:

```
FUNCTION printInterest(interests, products)
    IO cout << "Interest score"
    IF interests.empty() THEN
        IO cout << "No interest data"
        RETURN
    END IF
    i = 0
    WHILE i < (int)interests.size() DO
        CALL pos = findProduct(products, interests[i].productId)
        name = "-"
        IF pos != -1 THEN
            name = products[pos].name
        END IF
        CALL IO cout << interests[i].productId << " | " << name << " | "
            << interests[i].score << " | " << explainInterest(interests[i])
        i = i + 1
    END WHILE
    CALL top = findProduct(products, interests[0].productId)
    topName = "-"
    IF top != -1 THEN
        topName = products[top].name
    END IF
    IO cout << "Strongest interest: " << interests[0].productId
        << " - " << topName << " (score " << interests[0].score << ")"
END FUNCTION
```

## printReport

```cpp
void printReport(const vector<Session>& sessions, const Totals& t, double avg, int excluded, const vector<Interest>& interests, const vector<Product>& products)
```

![Flowchart printReport](T12-printReport.drawio.png)

Pseudocode:

```
FUNCTION printReport(sessions, t, avg, excluded, interests, products)
    CALL printSessionTable(sessions)
    IO cout << endl
    CALL printTotals(t, avg, excluded)
    IO cout << endl
    CALL printSessionDetail(sessions)
    IO cout << endl
    CALL printInterest(interests, products)
END FUNCTION
```