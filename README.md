# SmartRetail P2 – Group F01-G02

## Project Overview

SmartRetail P2 (Customer Journey Analyzer) is a C++17 group project that groups anonymous in-store events into sessions, then computes dwell time, conversion rates and an interest score for each product.

- Course: Fundamentals of Programming (C++), UEH ISB
- Lecturer: Lê Văn Thể ([@vvvanthe](https://github.com/vvvanthe))
- Group: F01-G02, topic P2 – Customer Journey Analyzer
- Design: [`docs/architecture.md`](docs/architecture.md), shared function names and flowchart conventions in [`docs/flowcharts/00-thiet-ke-chung.md`](docs/flowcharts/00-thiet-ke-chung.md)

## Problem

| | Description |
|---|---|
| Input | `customer_events.csv` (`session_id,timestamp,event,product_id`; `event` is `ENTER`, `VIEW`, `PICK`, `RETURN`, `PURCHASE` or `EXIT`; time is `HH:MM`; `ENTER`/`EXIT` have product `-`) and `products.csv` (`product_id,name,category,brand,price,rating`) in the data folder; command-line arguments `<data_folder> [--export <file.csv>]` |
| Processing | Read `products.csv` into `vector<Product>` and sort it by `product_id` (hand-written sort); read `customer_events.csv` line by line, check each line, find its product with a recursive binary search and add it to its session with `findOrCreateSession`, so interleaved sessions are grouped correctly; count `VIEW`, `PICK`, `RETURN`, `PURCHASE` per session and for the store; dwell time = `EXIT − ENTER` in minutes; 3 rates (View-to-Pick = PICK / VIEW, Pick-to-Purchase = PURCHASE / PICK, store conversion = sessions with at least 1 PURCHASE / sessions, × 100%, `fixed` + `setprecision(2)`); interest score per product (VIEW +1, PICK +3, RETURN −1, PURCHASE +5), sorted descending, equal scores by `product_id` ascending |
| Output | Console report: session table (dwell, view, pick, return, purchase), store totals and the 3 rates, session detail (products viewed, picked, returned, bought), interest score table and the product with the strongest interest with its name; warnings and errors on `cerr` with the file name and line number; with `--export`, the session table as CSV (`session_id,dwell_min,view,pick,return,purchase`, empty `dwell_min` for an `n/a` session); exit code `0` (success) or `1` (wrong arguments, a file cannot be opened or written, or the export path is an input file) |

## Assumptions and Limitations

- The first line of each CSV file is a header. Fields contain no commas, no quotes and no Vietnamese diacritics, as stated in the brief.
- All times in one file belong to the same day (`00:00`–`23:59`). A session that crosses midnight is treated as `EXIT` before `ENTER`, so its dwell time is `n/a`.
- A session without `ENTER` or `EXIT`, or with `EXIT` before `ENTER`, shows `n/a`, is left out of the average dwell time, and the number of excluded sessions is printed. When no session has a valid dwell time, the average is printed as `n/a`.
- If a session has more than one `ENTER` or `EXIT`, the later line overwrites the earlier one.
- A line of `customer_events.csv` is skipped with a warning when it has the wrong number of columns, an unknown event (e.g. `SCAN`), a bad time (e.g. `25:61`), a product code not in `products.csv` (e.g. `P999`), or a `VIEW`/`PICK`/`RETURN`/`PURCHASE` without a product.
- In `products.csv`, a line with the wrong number of columns or a duplicate `product_id` is skipped with a warning; the first occurrence is kept.
- Blank lines (including a lone `\r` from Windows files) are skipped without a warning; line numbers in warnings still count them.
- Product lists in the session detail keep every event in file order, so a product viewed twice appears twice.
- When a denominator is 0 (no VIEW, no PICK or no session), the rate is printed as `0.00%` and nothing is divided.
- `price` and `rating` are stored as text and are not used in calculations.
- The `--export` file must not be an input file: `products.csv`, `customer_events.csv` and `identity_links.csv` are refused in any letter case and with a trailing dot or space, and so is any other name (Windows short name, hard link) for the data folder's own input files.
- Sorting and searching are written by hand: insertion sort for products (T04), selection sort for interest scores (T10) and a recursive binary search; the data is small, so O(n²) sorting is fast enough.

## What this project does NOT do

- Boundary from the brief: P2 only answers "what happened in the store". It does **not** link anonymous sessions to real customers, does **not** open `identity_links.csv` and does **not** try to infer customer identity.
- It reads only `products.csv` and `customer_events.csv`; the other CSV files in `data/` (inventory, sales, promotions, transactions, feedback, store layout, daily store) are not read.
- It never changes the input files; `--export` only writes a new file and refuses any path that is an input file.
- It does not fix or guess bad data: invalid lines are skipped and reported, never corrected.
- It does not predict behaviour and does not recommend products.
- No menu, database, GUI or network access; all input comes from the command line and the CSV files.
- It uses only the course toolbox (sessions 1–7): functions, `struct`, `vector`, strings, file reading, hand-written sort and search; no classes, pointers, `map`, exceptions or `std::sort`. One exception, for the `--export` extension only: `isInputFile` (T13) uses `std::filesystem::equivalent` to detect another name for an input file.

## Team Members

| Member | GitHub Username | Role |
|---|---|---|
| Hoàng Đình Triển | [tienthinh202](https://github.com/tienthinh202) | Team Leader |
| Nguyễn Ngọc Hoàng Yến | [mickeyy08](https://github.com/mickeyy08) | Member |
| Đinh Thị Bảo Trâm | [Katherine1810](https://github.com/Katherine1810) | Member |
| Tạ Chí Kiên | [Sam649-hub](https://github.com/Sam649-hub) | Member |

## Project Structure

- `src/main.cpp` – C++ source code, one section per task (`// ===== Txx – ... =====`)
- `data/sample/` – Sample dataset (output must match section 6 of the brief)
- `data/full/` – Full dataset
- `data/edge/` – Edge-case datasets (`empty`, `dirty`)
- `docs/architecture.md` – Program design (call tree, structs, data flow, design decisions)
- `docs/flowcharts/` – Flowcharts (`.drawio` + `.png`) and pseudocode for every code task
- `docs/images/` – Images used in the documentation
- `tests/test_cases.md` – Test cases TC01–TC07 and unit test results
- `tests/expected/` – Expected output of each test case
- `tests/run_tests.sh` – Runs TC01–TC07 and compares with `tests/expected/`
- `tests/test_*.cpp`, `check_t09.cpp` – Unit test harnesses
- `bin/` – Compiled programs (not committed)
- `.github/` – Pull Request template

## Requirements

- C++17
- Git and GitHub
- VS Code or another C++ editor
- C++ compiler (g++ or compatible Clang; on Windows, MSYS2 UCRT64 g++)
- Git Bash, macOS or Linux shell to run `tests/run_tests.sh`

## Build Instructions

Run from the repository root:

```bash
mkdir -p bin
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o bin/p2
```

On Windows PowerShell, use `mkdir bin -Force` for the first line.

## Run Instructions

```bash
./bin/p2 <data_folder> [--export <file.csv>]
./bin/p2 data/sample
./bin/p2 data/full
./bin/p2 data/edge/empty
./bin/p2 data/edge/dirty
./bin/p2 data/sample --export sessions.csv
```

On Windows PowerShell, use `.\bin\p2` instead of `./bin/p2`.

## Tests

Test cases TC01–TC07 (rebuilds `bin/p2`, runs every case and compares the output with `tests/expected/`):

```bash
bash tests/run_tests.sh
```

Unit tests, one harness per task (run from the repository root):

| Task | Functions tested | Commands |
|---|---|---|
| T02b | `toMinutes` | `g++ -std=c++17 -Wall -Wextra -pedantic tests/test_t02b.cpp -o bin/test_t02b` then `./bin/test_t02b` |
| T05 | `isValidEvent`, `checkEventLine`, `loadEvents` | `g++ -std=c++17 -Wall -Wextra -pedantic tests/test_t05.cpp -o bin/test_t05` then `./bin/test_t05` |
| T08 | `percent`, `computeTotals` | `g++ -std=c++17 -Wall -Wextra -pedantic tests/test_t08.cpp -o bin/test_t08` then `./bin/test_t08` |
| T09 | `findOrCreateInterest`, `addInterest` | `g++ -std=c++17 -Wall -Wextra -pedantic check_t09.cpp -o bin/check_t09` then `./bin/check_t09` |
| T11 | `printSessionTable`, `printTotals` | `g++ -std=c++17 -Wall -Wextra -pedantic tests/test_t11.cpp -o bin/test_t11` then `./bin/test_t11` |
| T13 | `exportCsv`, `isInputFile`, `--export` in `main` | `g++ -std=c++17 -Wall -Wextra -pedantic tests/test_t13.cpp -o bin/test_t13` then `./bin/test_t13` |

Expected, Actual and Pass/Fail of every case are in [`tests/test_cases.md`](tests/test_cases.md).

## Git Workflow

1. Update the main branch using `git pull`.
2. Create a feature branch for each task (`feature/txx-...`, or `fix/...` for a fix after merge).
3. Implement the assigned task inside its own section of `src/main.cpp`.
4. Add a flowchart + pseudocode for coding tasks in `docs/flowcharts/`.
5. Build with `-Wall -Wextra -pedantic` and test the program on `data/sample`, `data/full` and `data/edge`.
6. Commit changes with a meaningful message, using your own GitHub account.
7. Push the feature branch to GitHub.
8. Create a Pull Request using the template (task, checks, test output, AI tools / references).
9. Request review from the assigned reviewer; the reviewer builds, tests and comments before approving.
10. Merge only after approval, then delete the branch.

Do not commit directly to `main` and do not use `git push --force` on shared branches.

## Task Assignment table

| ID | Task | Function / file | Assignee | Reviewer | Flowchart | PR |
|---|---|---|---|---|---|---|
| T01 | Repo skeleton + README | `.gitignore`, PR template, `README.md` | Triển (tienthinh202) | Yến (mickeyy08) | not needed | [#2](https://github.com/tienthinh202/smartretail-p2-group02/pull/2) |
| T02a | Flowchart + pseudocode of core function (M1) | `docs/flowcharts/T02-to-minutes.md` | Yến (mickeyy08) | Triển (tienthinh202) | yes | [#3](https://github.com/tienthinh202/smartretail-p2-group02/pull/3) |
| T02b | Convert HH:MM to minutes (code) - **core function** | `toMinutes` | Yến (mickeyy08) | Triển (tienthinh202) | yes | [#7](https://github.com/tienthinh202/smartretail-p2-group02/pull/7), [#13](https://github.com/tienthinh202/smartretail-p2-group02/pull/13) (code fix), [#19](https://github.com/tienthinh202/smartretail-p2-group02/pull/19) (flowchart fix) |
| T03 | Structs + read products.csv + main | `splitCsv`, `containsProduct`, `loadProducts`, `main` | Triển (tienthinh202) | Trâm (Katherine1810) | yes | [#8](https://github.com/tienthinh202/smartretail-p2-group02/pull/8) |
| T04 | Sort + recursive binary search | `sortProducts`, `binarySearch`, `findProduct` | Trâm (Katherine1810) | Kiên (Sam649-hub) | yes | [#10](https://github.com/tienthinh202/smartretail-p2-group02/pull/10), [#18](https://github.com/tienthinh202/smartretail-p2-group02/pull/18) (flowchart doc fix) |
| T05 | Read and validate customer_events.csv | `isValidEvent`, `checkEventLine`, `loadEvents` | Triển (tienthinh202) | Yến (mickeyy08) | yes | [#16](https://github.com/tienthinh202/smartretail-p2-group02/pull/16) |
| T06 | Group events into sessions | `findOrCreateSession`, `applyEvent` | Kiên (Sam649-hub) | Triển (tienthinh202) | yes | [#12](https://github.com/tienthinh202/smartretail-p2-group02/pull/12), [#21](https://github.com/tienthinh202/smartretail-p2-group02/pull/21) (flowchart fix) |
| T07 | Dwell time + average | `dwellTime`, `averageDwell` | Kiên (Sam649-hub) | Trâm (Katherine1810) | yes | [#22](https://github.com/tienthinh202/smartretail-p2-group02/pull/22) |
| T08 | Conversion rates + store totals | `percent`, `computeTotals` | Yến (mickeyy08) | Kiên (Sam649-hub) | yes | [#17](https://github.com/tienthinh202/smartretail-p2-group02/pull/17) |
| T09 | Interest score per product | `findOrCreateInterest`, `addInterest` | Kiên (Sam649-hub) | Yến (mickeyy08) | yes | [#24](https://github.com/tienthinh202/smartretail-p2-group02/pull/24) |
| T10 | Sort interest scores | `comesBefore`, `sortInterest` | Trâm (Katherine1810) | Triển (tienthinh202) | yes | [#20](https://github.com/tienthinh202/smartretail-p2-group02/pull/20) |
| T11 | Print session table + totals | `printSessionTable`, `printTotals` | Yến (mickeyy08) | Trâm (Katherine1810) | yes | [#25](https://github.com/tienthinh202/smartretail-p2-group02/pull/25) |
| T12 | Print session detail + interest + report | `joinList`, `printSessionDetail`, `explainInterest`, `printInterest`, `printReport` | Trâm (Katherine1810) | Yến (mickeyy08) | yes | [#23](https://github.com/tienthinh202/smartretail-p2-group02/pull/23) |
| T13 | Extension `--export` | `exportCsv`, `isInputFile`, `--export` in `main` | Triển (tienthinh202) | Kiên (Sam649-hub) | yes | [#28](https://github.com/tienthinh202/smartretail-p2-group02/pull/28) |
| T14 | Test cases TC01–TC07 (Expected) | `tests/test_cases.md`, `tests/expected/`, `tests/run_tests.sh` | Yến (mickeyy08) | Trâm (Katherine1810) | not needed | [#26](https://github.com/tienthinh202/smartretail-p2-group02/pull/26) |
| T15 | Architecture document | `docs/architecture.md` | Trâm (Katherine1810) | Triển (tienthinh202) | not needed | [#15](https://github.com/tienthinh202/smartretail-p2-group02/pull/15) |
| T16 | Slides | `docs/slides.pdf` | Triển (tienthinh202) | Kiên (Sam649-hub) | not needed | [#31](https://github.com/tienthinh202/smartretail-p2-group02/pull/31) |
| T17 | README sections + AI declaration | `README.md`, `.gitignore` | Triển (tienthinh202) | Kiên (Sam649-hub) | not needed | [#14](https://github.com/tienthinh202/smartretail-p2-group02/pull/14) |
| T18 | Run all tests, fill Actual + Pass/Fail | `tests/test_cases.md` | Yến (mickeyy08) | Kiên (Sam649-hub) | not needed | [#27](https://github.com/tienthinh202/smartretail-p2-group02/pull/27) |

## AI Tools Declaration

AI use is declared in each Pull Request ("AI tools / references") and summarised here. Every member reads, builds and tests the code of their own task and can explain it. The shared design in [`docs/flowcharts/00-thiet-ke-chung.md`](docs/flowcharts/00-thiet-ke-chung.md) (struct layout, function names and signatures, flowchart conventions) was prepared with Claude (Anthropic), as stated in that file.

| Task | Member | AI tool | Used for |
|---|---|---|---|
| T01 | Triển | Claude | Planning the task split (including splitting T02 into T02a/T02b, #4); Git/GitHub workflow, `.gitignore`, folder skeleton and the PR template |
| T02a | Yến | ChatGPT, Claude, GitHub Copilot | ChatGPT and Claude: explaining the requirements and reviewing the pseudocode and flowchart (edited in draw.io). Copilot: commit message and PR description |
| T02b | Yến | ChatGPT | Supporting and identifying errors, generating the test harness `tests/test_t02b.cpp`; Yến ran the tests and checked the results |
| T03 | Triển | Claude | Suggested the structs, `splitCsv`, `containsProduct`, `loadProducts` and `main`; drew the T03 flowcharts |
| T04 | Trâm | Claude | Suggested the code, pseudocode and flowcharts of `sortProducts`, `binarySearch` and `findProduct`; built, tested and checked against the flowcharts by Trâm |
| T05 | Triển | Claude | Suggested `isValidEvent`, `checkEventLine`, `loadEvents` and the 22 unit tests; drew the T05 flowcharts; applied Yến's review fixes |
| T06 | Kiên | ChatGPT, Claude | ChatGPT: PR preparation and reviewing the implementation; for the flowchart fix (#21), checking flowchart consistency and resizing the PNG. Claude: guidance in building the code and the flowcharts |
| T07 | Kiên | Claude, ChatGPT | Claude: guidance in building the code. ChatGPT: identifying errors and suggesting how to fix them, helping test the code and drafting the PR |
| T08 | Yến | ChatGPT, Claude | ChatGPT: explanations, pseudocode and flowchart guidance, test planning and verification commands. Claude: checking and testing the code |
| T09 | Kiên | Claude, ChatGPT | Claude: building the code (including the `loadEvents` integration from a kit Triển prepared with Claude) and organising the flowcharts. ChatGPT: checking for errors |
| T10 | Trâm | Claude | Suggested the code, pseudocode and flowcharts of `comesBefore` and `sortInterest`; built, tested and checked against the flowcharts by Trâm |
| T11 | Yến | Claude, ChatGPT | Claude: specification text, corrections to the pseudocode, review of the draw.io flowcharts, guidance on the C++ of `printSessionTable` and `printTotals`. ChatGPT: extra test T11-10 and a draft of the T11 section of `tests/test_cases.md` |
| T12 | Trâm | Claude | Suggested the code, pseudocode and flowcharts of the five T12 functions and a temporary test program; built, run on `data/sample`, `data/full`, `data/edge/empty` and checked by Trâm |
| T13 | Triển | Claude | Suggested `exportCsv`, `isInputFile`, the `--export` handling in `main` and the 25 unit tests; drew the T13 flowcharts; helped apply Kiên's two reviews |
| T14 | Yến | Claude | Reading the brief, computing the expected values with a separate script, `tests/run_tests.sh`, the files in `tests/expected/` and the TC table |
| T15 | Trâm | Claude | Drafted `docs/architecture.md`; corrected and updated by Trâm after review |
| T17 | Triển | Claude | Suggested the README sections and this declaration |
| T18 | Yến | Claude | Wording of the Actual column, the run summary table and the helper script that runs all test suites |
References: P2 brief and submission guide (lecturer), course slides for sessions 1–7, [cppreference.com](https://en.cppreference.com/) (`ifstream`, `ofstream`, `getline`, `string::substr`, `string::find_last_of`, `fixed`, `setprecision`, `std::filesystem::equivalent`), [draw.io](https://app.diagrams.net/) for flowcharts.

## Project Status

| Milestone | Deadline | Requirements | Status |
|---|---|---|---|
| M1 – Team setup | Sat 21/11, 23:59 | Public repo, locked `main`, invitations, repo skeleton + PR template, task assignment table (core function owner) | Done |
| M2 – Struct + flowchart | Thu 03/12, 23:59 | Read CSV files into vectors of structs, skip bad lines with warnings; core function flowchart + pseudocode; draft `docs/architecture.md`; each member ≥ 1 merged code PR | Done |
| M3 – Sample correct | Sun 06/12, 23:59 | `data/sample` matches expected output (TC01); `tests/test_cases.md` TC01–TC07 with Expected; each member ≥ 2 merged code PRs | Done: TC01–TC07 pass 9/9; merged code PRs: Triển #8, #16, #28; Yến #7, #17, #25; Trâm #10, #20, #23; Kiên #12, #22, #24 |
| FINAL – Tag `final` | Tue 08/12, 23:59 | Tag `final` on `main`; all 4 products; Actual column filled; `docs/slides.pdf` | Done: Actual + Pass/Fail filled (T18, #27); extension `--export` merged (T13, #28); `docs/slides.pdf` (T16, #31); tag `final` on `main` |
| REPORT – Presentation & cross viva | TBA (in class) | 5–10 min presentation + demo on `data/full`; cross viva | – |
