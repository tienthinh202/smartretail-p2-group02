# T10 - comesBefore + sortInterest

Người làm: Trâm. Reviewer: Triển.

Input: `vector<Interest>& v` chứa danh sách các sản phẩm khách hàng quan tâm (gồm `productId` và `score`). Output: `comesBefore` trả về `true` nếu phần tử `a` phải đứng trước `b`; `sortInterest` sắp xếp danh sách `v` giảm dần theo `score`, nếu bằng điểm thì tăng dần theo `productId`.

Điều kiện: `sortInterest` dùng thuật toán Selection Sort, phụ thuộc vào hàm so sánh `comesBefore`. Danh sách rỗng hoặc có 1 phần tử thì `sortInterest` giữ nguyên.

## comesBefore

```cpp
bool comesBefore(const Interest& a, const Interest& b)
```

![Flowchart comesBefore](T10-comesBefore.drawio.png)

Pseudocode: 

```
FUNCTION comesBefore(a,b)
    IF a.score != b.score THEN
        RETURN a.score > b.score
    END IF
    RETURN a.productId < b.productId
END FUNCTION
```

## sortInterest

```cpp
void sortInterest(vector<Interest>& v)
```

![Flowchart sortInterest](T10-sortInterest.drawio.png)

Pseudocode:

```
FUNCTION sortInterest(v)
    n = (int)v.size()
    i = 0
    WHILE i < n - 1 DO
        best = i
        j = i + 1
        WHILE j < n DO
            CALL cmp = comesBefore(v[j], v[best])
            IF cmp THEN
                best = j
            END IF
            j = j + 1
        END WHILE
        IF best != i THEN
            temp = v[i]
            v[i] = v[best]
            v[best] = temp
        END IF
        i = i + 1
    END WHILE
END FUNCTION
```
