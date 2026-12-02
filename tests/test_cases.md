# Test cases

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