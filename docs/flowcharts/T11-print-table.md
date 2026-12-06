# T11 — Session Table and Store Totals Output

## 1. Purpose

T11 prints the first two parts of the report: the session table and the store totals with the three conversion rates. It only formats values that other tasks already computed.

## 2. Function interfaces

| Function | Signature | Called by |
| --- | --- | --- |
| `printSessionTable` | `void printSessionTable(const vector<Session>& sessions)` | `printReport` (T12) |
| `printTotals` | `void printTotals(const Totals& t, double avg, int excluded)` | `printReport` (T12) |

## 3. Inputs and outputs

### 3.1 printSessionTable(sessions)

- Input: all sessions, in the order they were created.
- Uses `dwellTime(s)` (T07), which returns `-1` when the dwell time is `n/a`.
- Output to `cout`: a title with the number of sessions, a dashed line, a header row, and one row per session.

### 3.2 printTotals(t, avg, excluded)

- Input: `t` from `computeTotals` (T08); `avg` from `averageDwell` (T07), where `-1.0` means no valid session; `excluded` is the number of sessions left out of the average.
- Output to `cout`: the totals, the average dwell time with the excluded count, the three rates, and buyers / sessions.

Example for `data/sample`:

```text
STORE JOURNEY REPORT  (4 sessions)
--------------------------------
Session      Dwell     View  Pick  Return  Purchase
ANON-8821    15 min       3     2       1         1
...
TOTALS
Views: 7   Picks: 3   Returns: 1   Purchases: 2
Average dwell time      : 11.75 min  (excluded: 0)
View-to-Pick conversion : 42.86%
Pick-to-Purchase        : 66.67%
Store conversion rate   : 50.00%
Buyers / sessions       : 2 / 4
```

## 4. Output format rules

- Table columns: Session (left, width 13), Dwell (left, width 10), View (right, 4), Pick (right, 6), Return (right, 8), Purchase (right, 10).
- Dwell is printed as `<minutes> min`, or `n/a` when `dwellTime` returns `-1`.
- Rates are printed with `fixed` and `setprecision(2)`, followed by `%`.
- The average dwell time is printed with 2 decimals followed by `min`, or `n/a` when `avg < 0`. The excluded count is on the same line as `(excluded: N)`.
- Labels are padded so the colons line up.

## 5. Edge cases

- No sessions (`data/edge/empty`): the title shows `(0 sessions)`, the table has only the header, all counts and rates are `0` / `0.00%`, the average is `n/a`, and nothing is divided.
- A session without ENTER or EXIT, or with EXIT before ENTER, shows `n/a` in the table and is counted in `excluded`.
- If every session is excluded, the average line shows `n/a (excluded: <all>)`.

## 6. Scope

- T11 does not compute anything: counts and rates come from T08, dwell times from T07.
- It does not print the session detail or the interest scores (T12).
- It does not read files and does not open `identity_links.csv`.
- It is called from `printReport` (T12), not from `main()`.

## 7. Pseudocode

`PRINT_ROW` prints one table row: Session and Dwell left-aligned with widths 13 and 10, then View, Pick, Return and Purchase right-aligned with widths 4, 6, 8 and 10, followed by a newline.
`FORMAT_2DP` denotes a number displayed with exactly two decimal places.
These are notation helpers, not additional required C++ functions.

### 7.1 printSessionTable

```text
FUNCTION printSessionTable(sessions) RETURNS void
    PRINT "STORE JOURNEY REPORT  (", SIZE(sessions), " sessions)"
    PRINT "--------------------------------"
    PRINT_ROW("Session", "Dwell", "View", "Pick", "Return", "Purchase")

    i ← 0
    WHILE i < SIZE(sessions) DO
        dwell ← dwellTime(sessions[i])

        IF dwell = -1 THEN
            dwellText ← "n/a"
        ELSE
            dwellText ← TO_STRING(dwell) + " min"
        END IF

        PRINT_ROW(
            sessions[i].id,
            dwellText,
            sessions[i].views,
            sessions[i].picks,
            sessions[i].returns,
            sessions[i].purchases
        )

        i ← i + 1
    END WHILE

    RETURN
END FUNCTION
```

### 7.2 printTotals

```text
FUNCTION printTotals(t, avg, excluded) RETURNS void
    SET fixed-point output with 2 decimal places

    PRINT "TOTALS"
    PRINT "Views: ", t.views,
          "   Picks: ", t.picks,
          "   Returns: ", t.returns,
          "   Purchases: ", t.purchases

    IF avg < 0 THEN
        PRINT "Average dwell time      : n/a", "  (excluded: ", excluded, ")"
    ELSE
        PRINT "Average dwell time      : ", FORMAT_2DP(avg), " min",
              "  (excluded: ", excluded, ")"
    END IF

    PRINT "View-to-Pick conversion : ", FORMAT_2DP(t.viewToPick), "%"
    PRINT "Pick-to-Purchase        : ", FORMAT_2DP(t.pickToPurchase), "%"
    PRINT "Store conversion rate   : ", FORMAT_2DP(t.conversion), "%"
    PRINT "Buyers / sessions       : ", t.buyers, " / ", t.sessions

    RETURN
END FUNCTION
```

## 8. Flowcharts

### 8.1 printSessionTable

![Flowchart of printSessionTable](T11-printSessionTable.drawio.png)

### 8.2 printTotals

![Flowchart of printTotals](T11-printTotals.drawio.png)
