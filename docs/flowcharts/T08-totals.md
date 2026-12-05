# T08 — Conversion Rates and Store Totals

## 1. Purpose

Calculate store-wide event totals and conversion rates from the
session records prepared by the session-processing functions.

## 2. Function interfaces

- `double percent(int a, int b);`
- `void computeTotals(const vector<Session>& sessions, Totals& t);`

These interfaces follow the shared design in
[00-thiet-ke-chung.md](00-thiet-ke-chung.md).

## 3. Inputs and outputs

### 3.1 percent(a, b)

Inputs:
- `a`: numerator, a non-negative count.
- `b`: denominator, a non-negative count.

Output:
- Return `100.0 * a / b` when `b` is not zero.
- Return `0.0` when `b` is zero.

The assignment requires division-by-zero protection.
Returning `0.0` is the implementation convention used here.

Use floating-point arithmetic and do not round the result
inside this function.

### 3.2 computeTotals(sessions, t)

Inputs:
- `sessions`: the existing session records.
- Each session contains counts of VIEW, PICK, RETURN and PURCHASE events.

Output:
Overwrite `t` with the following results:

| Field | Meaning |
| --- | --- |
| `views` | Total VIEW events across all sessions |
| `picks` | Total PICK events across all sessions |
| `returns` | Total RETURN events across all sessions |
| `purchases` | Total PURCHASE events across all sessions |
| `buyers` | Number of sessions with at least one PURCHASE |
| `sessions` | Total number of session records |
| `viewToPick` | View-to-Pick percentage |
| `pickToPurchase` | Pick-to-Purchase percentage |
| `conversion` | Store conversion percentage |

This function returns `void`; results are written through `t`.
The input session records are not modified.

## 4. Calculation rules

The following formulas follow Section 4 of the assignment brief,
SmartRetail-de-P2-vi-en.pdf:

- View-to-Pick (%) = total PICK / total VIEW * 100
- Pick-to-Purchase (%) = total PURCHASE / total PICK * 100
- Store conversion (%) = sessions with at least one PURCHASE / total sessions * 100

Use `percent()` to calculate all three percentages.

Additional rules:
- Reset all fields in `t` before accumulating results.
- Count each session with one or more purchases as one buyer.
- Include sessions with no shopping events in the session count.
- Missing or invalid ENTER/EXIT times do not exclude a session
  from these totals; dwell-time validation belongs to T07.
- Sum event counts first, then calculate the percentages.
  Do not average individual session percentages.
- Do not cap event-based percentages at 100%.
- For an empty session list, all totals and percentages are zero.
- Repeated calls must replace previous totals rather than add to them.

## 5. Scope

These functions do not read CSV files, print output or calculate
dwell time. Percentage formatting to two decimal places belongs
to the output functions.

## 6. Pseudocode

### 6.1 percent

```text
FUNCTION percent(a, b) RETURNS real
    IF b = 0 THEN
        RETURN 0.0
    END IF

    RETURN 100.0 * a / b
END FUNCTION
```

### 6.2 computeTotals

```text
FUNCTION computeTotals(sessions, REFERENCE t) RETURNS void
    t.views ← 0
    t.picks ← 0
    t.returns ← 0
    t.purchases ← 0
    t.buyers ← 0
    t.sessions ← SIZE(sessions)
    t.viewToPick ← 0.0
    t.pickToPurchase ← 0.0
    t.conversion ← 0.0

    i ← 0
    WHILE i < SIZE(sessions) DO
        t.views ← t.views + sessions[i].views
        t.picks ← t.picks + sessions[i].picks
        t.returns ← t.returns + sessions[i].returns
        t.purchases ← t.purchases + sessions[i].purchases

        IF sessions[i].purchases > 0 THEN
            t.buyers ← t.buyers + 1
        END IF

        i ← i + 1
    END WHILE

    t.viewToPick ← percent(t.picks, t.views)
    t.pickToPurchase ← percent(t.purchases, t.picks)
    t.conversion ← percent(t.buyers, t.sessions)

    RETURN
END FUNCTION
```
## 7. Flowcharts

### 7.1 percent

![Flowchart of percent](T08-percent.drawio.png)

### 7.2 computeTotals

![Flowchart of computeTotals](T08-computeTotals.drawio.png)

### 7.3 main

The main function calls computeTotals after loadEvents succeeds.

![Main flowchart with computeTotals](T08-main.drawio.png)
