# Test cases

## TC01–TC07 — Required tests (P2 brief, section 7)

- Program under test: `bin/p2`, built with `g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o bin/p2`.
- Run all cases from the repository root: `bash tests/run_tests.sh`. It rebuilds `bin/p2`, runs every command below and compares the output with `tests/expected/<ID>.txt`.
- Expected values come from the brief (section 6 for `sample`, section 7 for the `full` cases) and were checked against the CSV files with a separate script that follows the rules of the brief, not with the C++ program. The files in `tests/expected/` store the program's report format after every number was checked.
- Actual and Pass/Fail were filled in T18 by running every command on macOS (g++ Apple clang, C++17) at commit `60b0f72` on 2026-12-06.

| ID | Scenario | Input (command) | Expected | Actual | Pass/Fail |
| --- | --- | --- | --- | --- | --- |
| TC01 | Normal: `data/sample` | `bin/p2 data/sample` | 4 sessions; ANON-8821 15 min 3/2/1/1, ANON-8822 11 min 2/0/0/0, ANON-8823 13 min 1/1/0/1, ANON-8824 8 min 1/0/0/0; Views 7, Picks 3, Returns 1, Purchases 2; average 11.75 min; 42.86%, 66.67%, 50.00%; buyers 2 / 4; interest P001 10, P005 9, P003 3, P002 1, P006 1, P007 1; strongest P001 Nike Pegasus 41 | Same numbers: rows 15/11/13/8 min with 3/2/1/1, 2/0/0/0, 1/1/0/1, 1/0/0/0; totals 7/3/1/2; average 11.75 min (excluded: 0); 42.86%, 66.67%, 50.00%; 2 / 4; interest P001 10, P005 9, P003 3, P002 1, P006 1, P007 1; `Strongest interest: P001 - Nike Pegasus 41 (score 10)` | PASS |
| TC02 | Interleaved sessions in `full` | `bin/p2 data/full 2>/dev/null \| grep -E 'sessions\)\|^ANON-(9048\|9074) '` | 120 sessions; ANON-9048 30 min 6/3/2/1 and ANON-9074 31 min 5/3/0/3, each in exactly one row | `(120 sessions)`; ANON-9048 30 min 6/3/2/1; ANON-9074 31 min 5/3/0/3; one row each | PASS |
| TC03 | Missing ENTER or EXIT: ANON-9013, 9047, 9060, 9088 | `bin/p2 data/full 2>/dev/null \| grep -E '^ANON-(9013\|9047\|9060\|9088) \|^Average dwell'` | the four sessions show `n/a`; average 12.66 min over 116 sessions, `excluded: 4` | the four sessions show `n/a` with their counts; `Average dwell time      : 12.66 min  (excluded: 4)` | PASS |
| TC04a | Bad lines in `full`: `SCAN`, `25:61`, `P999`, PICK without product | `bin/p2 data/full 2>&1 >/dev/null; echo exit=$?` | 6 warnings with line numbers on `cerr` (products.csv 43, 44; customer_events.csv 787, 788, 789, 790); program continues and exits normally (`exit=0`) | 6 warnings: products.csv lines 43 and 44, customer_events.csv lines 787, 788, 789, 790; the report is still printed; `exit=0` | PASS |
| TC04b | Bad data in `edge/dirty` | `bin/p2 data/edge/dirty; echo exit=$?` | 2 sessions X1 (EXIT before ENTER) and X2 (no ENTER/EXIT) both `n/a`; `excluded: 2`; no crash, `exit=0` | `(2 sessions)`; X1 and X2 both `n/a`; `excluded: 2`; no crash; `exit=0` | PASS |
| TC05 | Empty data | `bin/p2 data/edge/empty; echo exit=$?` | `0 sessions`, all rates `0.00%`, average `n/a`, `No interest data`, no division by 0, `exit=0` | `(0 sessions)`; rates `0.00%`; average `n/a`; `No interest data`; `exit=0` | PASS |
| TC06 | Session that enters and exits without viewing: ANON-9005, 9071 | `bin/p2 data/full 2>/dev/null \| grep -E 'sessions\)\|^ANON-(9005\|9071) '` | both counted in the 120 sessions: ANON-9005 2 min and ANON-9071 1 min, all counts 0 | `(120 sessions)`; ANON-9005 2 min 0/0/0/0; ANON-9071 1 min 0/0/0/0 | PASS |
| TC07a | Equal scores in `sample` | `bin/p2 data/sample 2>/dev/null \| grep -E '^P00(2\|6\|7) '` | P002, P006, P007 (all score 1) in this order | P002, P006, P007, each with score 1, in this order | PASS |
| TC07b | Equal scores in `full` (score 26) | `bin/p2 data/full 2>/dev/null \| grep -E '^P0(05\|11\|36) '` | P005, P011, P036 (all score 26) in this order | P005, P011, P036, each with score 26, in this order | PASS |

### Run summary

| Suite | Command | Result |
| --- | --- | --- |
| T02b | `g++ -std=c++17 -Wall -Wextra -pedantic tests/test_t02b.cpp -o bin/test_t02b && ./bin/test_t02b` | 17/17 passed |
| T05 | `g++ -std=c++17 -Wall -Wextra -pedantic tests/test_t05.cpp -o bin/test_t05 && ./bin/test_t05` | 22/22 passed |
| T08 | `g++ -std=c++17 -Wall -Wextra -pedantic tests/test_t08.cpp -o bin/test_t08 && ./bin/test_t08` | 15/15 passed |
| T09 | `g++ -std=c++17 -Wall -Wextra -pedantic check_t09.cpp -o bin/check_t09 && ./bin/check_t09` | 5 PASS |
| T11 | `g++ -std=c++17 -Wall -Wextra -pedantic tests/test_t11.cpp -o bin/test_t11 && ./bin/test_t11` | 10/10 passed |
| TC01–TC07 | `bash tests/run_tests.sh` | pass=9 fail=0 |

All builds printed no compiler warnings (`-Wall -Wextra -pedantic`).


## Function tests – T02b

- Tested on: 2026-11-24
- Environment: macOS, Apple clang 21.0.0
- Tested commit: 3dcb7d4
- Related PR: #7
- Test harness: `tests/test_t02b.cpp`
- Result: 17/17 tests passed.
- Compilation: no errors or warnings with `-std=c++17 -Wall -Wextra -pedantic`.

### How to run

Run these commands from the repository root:

```bash
clang++ -std=c++17 -Wall -Wextra -pedantic tests/test_t02b.cpp -o /tmp/test_t02b
/tmp/test_t02b
```

The executable runs all 17 cases. Match each output line to its test ID.

Before each case, `minutes` is set to -1 and `error` is set to
"Previous error". The test checks the return value, minutes,
and exact error message.

### Expected error messages

- E1: Time must contain exactly 5 characters
- E2: Time must use HH:MM format
- E3: Hour and minute must contain only digits
- E4: Hour must be between 00 and 23
- E5: Minute must be between 00 and 59

In Expected, values are listed as return value, minutes, and error.
For invalid input, minutes must remain -1.
Quotation marks delimit inputs; spaces inside them are part of the input.

### Results

| ID | Scenario | Input (command) | Expected | Actual | Pass/Fail |
| --- | --- | --- | --- | --- | --- |
| T02b-01 | Midnight / lower boundary | `/tmp/test_t02b` — case 01: `"00:00"` | true; 0; empty error | `return=true, minutes=0, error=""` | PASS |
| T02b-02 | Valid time with leading zeros | `/tmp/test_t02b` — case 02: `"09:05"` | true; 545; empty error | `return=true, minutes=545, error=""` | PASS |
| T02b-03 | Valid midday time | `/tmp/test_t02b` — case 03: `"12:30"` | true; 750; empty error | `return=true, minutes=750, error=""` | PASS |
| T02b-04 | Upper valid boundary | `/tmp/test_t02b` — case 04: `"23:59"` | true; 1439; empty error | `return=true, minutes=1439, error=""` | PASS |
| T02b-05 | Hour exceeds 23 | `/tmp/test_t02b` — case 05: `"24:00"` | false; -1; E4 | `return=false, minutes=-1, error="Hour must be between 00 and 23"` | PASS |
| T02b-06 | Minute exceeds 59 | `/tmp/test_t02b` — case 06: `"00:60"` | false; -1; E5 | `return=false, minutes=-1, error="Minute must be between 00 and 59"` | PASS |
| T02b-07 | Both ranges invalid; hour checked first | `/tmp/test_t02b` — case 07: `"25:61"` | false; -1; E4 | `return=false, minutes=-1, error="Hour must be between 00 and 23"` | PASS |
| T02b-08 | Empty input | `/tmp/test_t02b` — case 08: `""` | false; -1; E1 | `return=false, minutes=-1, error="Time must contain exactly 5 characters"` | PASS |
| T02b-09 | Input too short | `/tmp/test_t02b` — case 09: `"9:05"` | false; -1; E1 | `return=false, minutes=-1, error="Time must contain exactly 5 characters"` | PASS |
| T02b-10 | Input too long | `/tmp/test_t02b` — case 10: `"09:050"` | false; -1; E1 | `return=false, minutes=-1, error="Time must contain exactly 5 characters"` | PASS |
| T02b-11 | Incorrect separator | `/tmp/test_t02b` — case 11: `"09-05"` | false; -1; E2 | `return=false, minutes=-1, error="Time must use HH:MM format"` | PASS |
| T02b-12 | Non-digit at index 0 | `/tmp/test_t02b` — case 12: `"a9:05"` | false; -1; E3 | `return=false, minutes=-1, error="Hour and minute must contain only digits"` | PASS |
| T02b-13 | Non-digit at index 1 | `/tmp/test_t02b` — case 13: `"0a:05"` | false; -1; E3 | `return=false, minutes=-1, error="Hour and minute must contain only digits"` | PASS |
| T02b-14 | Non-digit at index 3 | `/tmp/test_t02b` — case 14: `"09:a5"` | false; -1; E3 | `return=false, minutes=-1, error="Hour and minute must contain only digits"` | PASS |
| T02b-15 | Non-digit at index 4 | `/tmp/test_t02b` — case 15: `"09:0a"` | false; -1; E3 | `return=false, minutes=-1, error="Hour and minute must contain only digits"` | PASS |
| T02b-16 | Space replaces first digit | `/tmp/test_t02b` — case 16: `" 9:05"` | false; -1; E3 | `return=false, minutes=-1, error="Hour and minute must contain only digits"` | PASS |
| T02b-17 | Extra trailing space | `/tmp/test_t02b` — case 17: `"09:05 "` | false; -1; E1 | `return=false, minutes=-1, error="Time must contain exactly 5 characters"` | PASS |

Actual values above were transcribed from the test run.

```text
Result: 17/17 tests passed
```

### Scope

These are function-level tests calling `toMinutes()` from
`src/main.cpp`. The test harness is included in the repository.

Full application tests with `data/sample`, `data/full`, and
`data/edge` have not been run as part of this verification.

## T08 — percent and computeTotals
### Test setup

- Environment: macOS, clang++, C++17.
- Test harness: `tests/test_t08.cpp`.
- Implementation under test: `src/main.cpp`.
- Floating-point comparisons use an absolute tolerance of `0.000001`.
- Percentages below are displayed to six decimal places; the functions do not round their results.
- Tested commit: `fb232a9` (implementation and test harness).

Run from the repository root:

```bash
clang++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o /tmp/smartretail-app &&
clang++ -std=c++17 -Wall -Wextra -pedantic tests/test_t08.cpp -o /tmp/test_t08 &&
/tmp/test_t08
```

### Input and output notation

Each input session is written as `(views, picks, returns, purchases)`.

For `computeTotals`, results are listed in this order:

`(views, picks, returns, purchases, buyers, sessions; viewToPick, pickToPurchase, conversion)`

All cases run together using `/tmp/test_t08`. Case IDs below match the harness output.

### Results

| ID | Scenario | Input (command) | Expected | Actual | Pass/Fail |
| --- | --- | --- | --- | --- | --- |
| T08-01 | Zero numerator and denominator | `/tmp/test_t08`, case 01: `percent(0, 0)` | `0.000000` | `0.000000` | PASS |
| T08-02 | Nonzero numerator, zero denominator | `/tmp/test_t08`, case 02: `percent(5, 0)` | `0.000000` | `0.000000` | PASS |
| T08-03 | Zero numerator | `/tmp/test_t08`, case 03: `percent(0, 5)` | `0.000000` | `0.000000` | PASS |
| T08-04 | Fractional percentage | `/tmp/test_t08`, case 04: `percent(1, 3)` | `33.333333` | `33.333333` | PASS |
| T08-05 | Exactly 100 percent | `/tmp/test_t08`, case 05: `percent(4, 4)` | `100.000000` | `100.000000` | PASS |
| T08-06 | Percentage above 100 | `/tmp/test_t08`, case 06: `percent(3, 2)` | `150.000000` | `150.000000` | PASS |
| T08-07 | Empty session list | `/tmp/test_t08`, case 07: `[]` | `(0,0,0,0,0,0; 0.000000,0.000000,0.000000)` | `(0,0,0,0,0,0; 0.000000,0.000000,0.000000)` | PASS |
| T08-08 | One inactive session still counts | `/tmp/test_t08`, case 08: `[(0,0,0,0)]` | `(0,0,0,0,0,1; 0.000000,0.000000,0.000000)` | `(0,0,0,0,0,1; 0.000000,0.000000,0.000000)` | PASS |
| T08-09 | Multiple purchases count as one buyer | `/tmp/test_t08`, case 09: `[(8,4,1,2)]` | `(8,4,1,2,1,1; 50.000000,50.000000,100.000000)` | `(8,4,1,2,1,1; 50.000000,50.000000,100.000000)` | PASS |
| T08-10 | Mixed sessions; calculate rates from aggregate counts | `/tmp/test_t08`, case 10: `[(4,2,1,1),(2,1,0,1),(1,0,0,0),(0,0,0,0)]` | `(7,3,1,2,2,4; 42.857143,66.666667,50.000000)` | `(7,3,1,2,2,4; 42.857143,66.666667,50.000000)` | PASS |
| T08-11 | Repeated call does not accumulate old totals | `/tmp/test_t08`, case 11: repeat case 10 using the same `t` | `(7,3,1,2,2,4; 42.857143,66.666667,50.000000)` | `(7,3,1,2,2,4; 42.857143,66.666667,50.000000)` | PASS |
| T08-12 | Empty input clears all previous results | `/tmp/test_t08`, case 12: `[]`, reusing `t` from case 11 | `(0,0,0,0,0,0; 0.000000,0.000000,0.000000)` | `(0,0,0,0,0,0; 0.000000,0.000000,0.000000)` | PASS |
| T08-13 | Zero views and picks with a purchase | `/tmp/test_t08`, case 13: `[(0,0,0,1)]` | `(0,0,0,1,1,1; 0.000000,0.000000,100.000000)` | `(0,0,0,1,1,1; 0.000000,0.000000,100.000000)` | PASS |
| T08-14 | Returns counted separately; rates are not capped | `/tmp/test_t08`, case 14: `[(2,3,2,4)]` | `(2,3,2,4,1,1; 150.000000,133.333333,100.000000)` | `(2,3,2,4,1,1; 150.000000,133.333333,100.000000)` | PASS |
| T08-15 | Include sessions regardless of timestamps | `/tmp/test_t08`, case 15: `[(2,1,0,1),(2,1,0,0)]`; first has `enter=exit=-1`, second has `enter=600, exit=500` | `(4,2,0,1,1,2; 50.000000,50.000000,50.000000)` | `(4,2,0,1,1,2; 50.000000,50.000000,50.000000)` | PASS |

Actual values were confirmed by rerunning all 15 tests on 2026-12-05 at commit `fb232a9`.

```text
Result: 15/15 tests passed
```

### Scope

These are function-level tests calling `percent()` and `computeTotals()` from `src/main.cpp`.

The harness constructs session counters directly. It verifies aggregation, buyer counting, division-by-zero handling, and resetting results between calls.

Building `src/main.cpp` with `-std=c++17 -Wall -Wextra -pedantic` succeeded with no compiler warnings.

### Application smoke checks

Run on 2026-12-05 after adding the `computeTotals(sessions, totals)` call to `main()`.

| Command | Observed result | Exit code |
| --- | --- | --- |
| `/tmp/smartretail-app data/sample` | No warnings | 0 |
| `/tmp/smartretail-app data/full` | 6 data warnings; invalid rows skipped | 0 |
| `/tmp/smartretail-app data/edge/empty` | No warnings | 0 |
| `/tmp/smartretail-app data/edge/dirty` | No warnings | 0 |
| `/tmp/smartretail-app data/nonexistent_t08` | Error: cannot open data/nonexistent_t08/products.csv | 1 |

The six warnings for `data/full` concern an incorrect column count, duplicate product ID P005, unknown event SCAN, unknown product ID P999, an invalid hour, and PICK without a product ID.

These checks verify application execution and error handling. They do not verify printed report values; totals and rates are checked by the 15 function-level tests above.

## Function tests – T05

- Tested on: 2026-12-02
- Environment: Windows, g++ (MSYS2 UCRT64)
- Related PR: #16
- Test harness: `tests/test_t05.cpp`
- Result: 22/22 tests passed.
- Compilation: no errors or warnings with `-std=c++17 -Wall -Wextra -pedantic`.

### How to run

```bash
g++ -std=c++17 -Wall -Wextra -pedantic tests/test_t05.cpp -o bin/test_t05
./bin/test_t05
```

The harness reads `data/sample`, `data/full` and `data/edge/empty`, so run it from the repository root.
The `Error:` and `Warning:` lines printed between the results are expected: T05-12 opens a missing file and T05-18 reads `data/full`, which has bad lines.

### Results

| ID | Scenario | Expected | Actual | Pass/Fail |
| --- | --- | --- | --- | --- |
| T05-01 | `isValidEvent`: 6 valid events | true | true | PASS |
| T05-02 | `isValidEvent`: `SCAN` | false | false | PASS |
| T05-03 | `isValidEvent`: lower case `enter` | false | false | PASS |
| T05-04 | `ENTER` with product `-`, `10:01` | true, minutes = 601 | true, 601 | PASS |
| T05-05 | `VIEW P001` | true | true | PASS |
| T05-06 | 3 columns | false, "expected 4 columns" | same | PASS |
| T05-07 | empty session_id | false, "missing session_id" | same | PASS |
| T05-08 | `SCAN` (TC04) | false, "unknown event SCAN" | same | PASS |
| T05-09 | `25:61` (TC04) | false, "Hour must be between 00 and 23" | same | PASS |
| T05-10 | `PICK` with `-` (TC04) | false, "missing product_id for PICK" | same | PASS |
| T05-11 | `P999` (TC04) | false, "unknown product_id P999" | same | PASS |
| T05-12 | missing `customer_events.csv` | `loadEvents` returns false | false | PASS |
| T05-13 | `data/sample` | 4 sessions | 4 | PASS |
| T05-14 | ANON-8821 (section 6) | 10:01–10:16, V3 K2 R1 B1 | same | PASS |
| T05-15 | ANON-8822 (section 6) | 10:20–10:31, V2 K0 R0 B0 | same | PASS |
| T05-16 | ANON-8823 (section 6) | 11:02–11:15, V1 K1 R0 B1 | same | PASS |
| T05-17 | ANON-8824 (section 6) | 11:40–11:48, V1 K0 R0 B0 | same | PASS |
| T05-18 | `data/full` interleaved lines (TC02) | 120 sessions | 120 | PASS |
| T05-19 | ANON-9013, 9047, 9088 (TC03) | exit = -1 | -1 | PASS |
| T05-20 | ANON-9060 (TC03) | enter = -1 | -1 | PASS |
| T05-21 | ANON-9005, 9071 (TC06) | zero counts | zero | PASS |
| T05-22 | `data/edge/empty` (TC05) | 0 sessions, no crash | 0 | PASS |

```text
Result: 22/22 tests passed
```
## Function tests – T09

### How to run

```bash
g++ -std=c++17 -Wall -Wextra -pedantic check_t09.cpp -o bin/check_t09.exe
./bin/check_t09.exe
```

### Results

| ID | Scenario | Expected | Actual | Pass/Fail |
| --- | --- | --- | --- | --- |
| T09-01 | Repeated product ID | Reuse existing index | Same index | PASS |
| T09-02 | ENTER, EXIT and unknown events | No interest records created | 0 records | PASS |
| T09-03 | RETURN only | Negative score of -1 | -1 | PASS |
| T09-04 | VIEW, PICK, RETURN and PURCHASE on the same product | Score = 8, each counter = 1 | Score = 8, each counter = 1 | PASS |
| T09-05 | Different product IDs | Independent scores | P001 = 8, P002 = 1 | PASS |
| T09-06 | data/sample | 6 products, P001 = 10, P005 = 9, P003 = 3 | Same as expected | PASS |
| T09-07 | data/full | 40 products with correct counters and scores | 40 products | PASS |
| T09-08 | data/edge/empty | No interest records | 0 records | PASS |
| T09-09 | data/edge/dirty | Only valid product events contribute | 1 product | PASS |

### Scope

The tests verify product lookup, record creation, interest scoring,
negative scores, ignored events and integration with loadEvents().

## T11 — printSessionTable and printTotals

### Test setup

- Environment: macOS, g++ (Apple clang), C++17.
- Test harness: `tests/test_t11.cpp`.
- Implementation under test: `src/main.cpp`.
- The harness redirects `cout` into a string and compares the complete printed text exactly, including every space and line break.
- Tested commit: `f0c469d` (implementation, test harness and T07 merged from `main`).

Run from the repository root:

```bash
mkdir -p bin
g++ -std=c++17 -Wall -Wextra -pedantic tests/test_t11.cpp -o bin/test_t11 &&
./bin/test_t11
```

### Output notation

`printSessionTable` always prints the title `STORE JOURNEY REPORT  (N sessions)`, a line of 32 dashes and the header row. Its output is written as:

`(N sessions); id, dwell, views/picks/returns/purchases; ...`

`printTotals` output is written as:

`(views/picks/returns/purchases); avg <average>, excluded <count>; viewToPick, pickToPurchase, conversion; buyers <buyers / sessions>`

All cases run together using `bin/test_t11`. Case IDs below match the harness output.

### Results

| ID | Scenario | Input (command) | Expected | Actual | Pass/Fail |
| --- | --- | --- | --- | --- | --- |
| T11-01 | Empty session table | `bin/test_t11`, case 01: `sessions = []` | `(0 sessions); no rows` | `(0 sessions); no rows` | PASS |
| T11-02 | Valid dwell and aligned counters | `bin/test_t11`, case 02: `id=ANON-8821, enter=600, exit=615, counts=(3,2,1,1)` | `(1 sessions); ANON-8821, 15 min, 3/2/1/1` | `(1 sessions); ANON-8821, 15 min, 3/2/1/1` | PASS |
| T11-03 | Missing timestamps | `bin/test_t11`, case 03: `id=ANON-8822, enter=-1, exit=-1, all counters=0` | `(1 sessions); ANON-8822, n/a, 0/0/0/0` | `(1 sessions); ANON-8822, n/a, 0/0/0/0` | PASS |
| T11-04 | Exit before enter | `bin/test_t11`, case 04: `id=ANON-8822, enter=615, exit=600, all counters=0` | `(1 sessions); ANON-8822, n/a, 0/0/0/0` | `(1 sessions); ANON-8822, n/a, 0/0/0/0` | PASS |
| T11-05 | Preserve row order and display zero dwell | `bin/test_t11`, case 05: `ANON-8821: 15 minutes; ANON-8822: 0 minutes` | `(2 sessions); ANON-8821, 15 min, 3/2/1/1; ANON-8822, 0 min, 0/0/0/0` | `(2 sessions); ANON-8821, 15 min, 3/2/1/1; ANON-8822, 0 min, 0/0/0/0` | PASS |
| T11-06 | Totals and rounding to two decimal places | `bin/test_t11`, case 06: `counts=(7,3,1,2), buyers=2, sessions=4, avg=11.75, excluded=0` | `(7/3/1/2); avg 11.75 min, excluded 0; 42.86%, 66.67%, 50.00%; buyers 2 / 4` | `(7/3/1/2); avg 11.75 min, excluded 0; 42.86%, 66.67%, 50.00%; buyers 2 / 4` | PASS |
| T11-07 | Empty totals and unavailable average | `bin/test_t11`, case 07: `all totals=0, avg=-1.0, excluded=0` | `(0/0/0/0); avg n/a, excluded 0; 0.00%, 0.00%, 0.00%; buyers 0 / 0` | `(0/0/0/0); avg n/a, excluded 0; 0.00%, 0.00%, 0.00%; buyers 0 / 0` | PASS |
| T11-08 | Display excluded session count | `bin/test_t11`, case 08: `all event counters=0, sessions=2, avg=-1.0, excluded=2` | `(0/0/0/0); avg n/a, excluded 2; 0.00%, 0.00%, 0.00%; buyers 0 / 2` | `(0/0/0/0); avg n/a, excluded 2; 0.00%, 0.00%, 0.00%; buyers 0 / 2` | PASS |
| T11-09 | Zero average and rates above 100 percent | `bin/test_t11`, case 09: `counts=(2,3,2,4), buyers=1, sessions=1, avg=0.0, excluded=0` | `(2/3/2/4); avg 0.00 min, excluded 0; 150.00%, 133.33%, 100.00%; buyers 1 / 1` | `(2/3/2/4); avg 0.00 min, excluded 0; 150.00%, 133.33%, 100.00%; buyers 1 / 1` | PASS |
| T11-10 | Four sessions from the brief sample | `bin/test_t11`, case 10: `ANON-8821..8824, dwell 15/11/13/8 min, counts as in brief section 6` | `(4 sessions); ANON-8821, 15 min, 3/2/1/1; ANON-8822, 11 min, 2/0/0/0; ANON-8823, 13 min, 1/1/0/1; ANON-8824, 8 min, 1/0/0/0` | `(4 sessions); ANON-8821, 15 min, 3/2/1/1; ANON-8822, 11 min, 2/0/0/0; ANON-8823, 13 min, 1/1/0/1; ANON-8824, 8 min, 1/0/0/0` | PASS |

Actual values were confirmed by running all 10 tests on 2026-12-06 at commit `f0c469d`.

```text
Result: 10/10 tests passed
```

### Scope

These are function-level tests calling `printSessionTable()` and `printTotals()` from `src/main.cpp`.

The harness builds `Session` and `Totals` values directly. It verifies the title, column widths, `n/a` handling, the excluded count and two-decimal rounding, not the counts or rates themselves (tested in T07 and T08).

Building `src/main.cpp` and `tests/test_t11.cpp` with `-std=c++17 -Wall -Wextra -pedantic` printed no compiler warnings.

The Purchase column is 2 spaces wider than the brief's sample output; the brief allows different alignment. `printSessionTable()` and `printTotals()` are called by `printReport()` (T12), so the full report on `data/sample`, `data/full` and `data/edge` is checked after T12 is merged (T14, T18).


## Function tests – T13

- Tested on: 2026-12-06
- Environment: Windows, g++ (MSYS2 UCRT64)
- Related PR: T13 (`feature/t13-export`)
- Test harness: `tests/test_t13.cpp`
- Result: 25/25 tests passed (T13-16 to T13-25 added after Kiên's two reviews on PR #28).
- Compilation: no errors or warnings with `-std=c++17 -Wall -Wextra -pedantic`.

### How to run

```bash
mkdir -p bin
g++ -std=c++17 -Wall -Wextra -pedantic tests/test_t13.cpp -o bin/test_t13
./bin/test_t13
```

Run it from the repository root: the harness reads `data/sample`, `data/full`, `data/edge/dirty` and `data/edge/empty`, and writes a temporary file `bin/test_t13_out.csv`, which it deletes at the end.
T13-01 to T13-06 call `exportCsv()` directly. T13-07 to T13-15 call the program's `main()` with command-line arguments, capturing `cout` and `cerr`.
The `Error: cannot write no_such_folder/out.csv` line printed during T13-06 is expected.

### Results

| ID | Scenario | Expected | Actual | Pass/Fail |
| --- | --- | --- | --- | --- |
| T13-01 | No sessions | returns true, file has the header only | same | PASS |
| T13-02 | Valid dwell 10:00 → 10:15 | `ANON-8821,15,3,2,1,1` | same | PASS |
| T13-03 | Missing ENTER, missing EXIT | `dwell_min` empty: `A,,1,0,0,0` and `B,,0,1,0,0` | same | PASS |
| T13-04 | EXIT before ENTER | `X1,,0,0,0,0` | same | PASS |
| T13-05 | ENTER and EXIT at the same minute | `Z,0,0,0,0,0` (0, not empty) | same | PASS |
| T13-06 | Folder does not exist | returns false, `Error: cannot write ...` on `cerr` | same | PASS |
| T13-07 | `p2 data/sample --export <file>` | exit 0; header + 4 rows: 8821 15, 8822 11, 8823 13, 8824 8 min | same | PASS |
| T13-08 | Report with and without `--export` | `cout` output identical | identical | PASS |
| T13-09 | `data/full --export` | exit 0, 121 lines (header + 120 sessions) | 121 lines | PASS |
| T13-10 | `data/full`: n/a sessions (TC03) | only ANON-9060, 9013, 9047, 9088 have an empty `dwell_min` | same | PASS |
| T13-11 | `data/edge/dirty --export` | exit 0; `X1,,0,0,0,0` and `X2,,1,0,0,0` | same | PASS |
| T13-12 | `data/edge/empty --export` | exit 0, header only | same | PASS |
| T13-13 | `--export` without a file name | exit 1, usage on `cerr` | same | PASS |
| T13-14 | Unknown option `--csv` | exit 1, usage on `cerr` | same | PASS |
| T13-15 | `--export no_such_folder/out.csv` | exit 1, `Error: cannot write no_such_folder/out.csv` | same | PASS |
| T13-16 | `--export ""` (empty file name) | exit 1, usage on `cerr` | same | PASS |
| T13-17 | `--export bin/products.csv` | exit 1, `Error: --export must not overwrite an input file: bin/products.csv`; no report, no file written | same | PASS |
| T13-18 | `--export bin\customer_events.csv` (backslash) | exit 1, same error; no report, no file written | same | PASS |
| T13-19 | `--export bin/identity_links.csv` | exit 1, same error; no report, no file written | same | PASS |

| T13-20 | `--export bin/t13_in/PRODUCTS.CSV` (copy of `data/sample` in `bin/t13_in`) | exit 1, input-file error; `products.csv` unchanged | same | PASS |
| T13-21 | `--export bin/t13_in/Customer_Events.Csv` | exit 1, input-file error; `products.csv` unchanged | same | PASS |
| T13-22 | `--export "bin/t13_in/products.csv."` (trailing dot) | exit 1, input-file error; `products.csv` unchanged | same | PASS |
| T13-23 | `--export "bin/t13_in/products.csv "` (trailing space) | exit 1, input-file error; `products.csv` unchanged | same | PASS |
| T13-24 | `--export bin/t13_in/other.csv`, a hard link to `bin/t13_in/products.csv` | exit 1 (caught by `filesystem::equivalent`); `products.csv` unchanged | same | PASS |
| T13-25 | `--export bin/t13_in/report.csv` (normal name in the data folder) | exit 0, header + 4 rows | same | PASS |

T13-17 to T13-25 only use paths under `bin/` (T13-20 to T13-25 work on a copy of `data/sample` in `bin/t13_in`, deleted at the end), so the real files in `data/` are never at risk even if the check failed.
The `fout.fail()` check after writing (Kiên's review, point 4) cannot be triggered from a portable test; it was checked manually on Linux with `--export /dev/full`, which prints `Error: failed while writing /dev/full` and exits with 1.

```text
Result: 25/25 tests passed
```
