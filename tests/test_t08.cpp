#include <cmath>
#include <iostream>

// Use the actual implementation, but rename its main function.
#define main project_main
#include "../src/main.cpp"
#undef main

bool nearlyEqual(double actual, double expected) {
    return std::fabs(actual - expected) < 0.000001;
}

void report(const string& name, bool passed,
            int& passedCount, int& totalCount) {
    totalCount = totalCount + 1;

    if (passed) {
        passedCount = passedCount + 1;
        cout << name << " | PASS\n";
    } else {
        cout << name << " | FAIL\n";
    }
}

void checkPercent(const string& name, int a, int b,
                  double expected,
                  int& passedCount, int& totalCount) {
    double actual = percent(a, b);

    cout << "  percent(" << a << ", " << b << ")"
         << " | expected=" << expected
         << " | actual=" << actual << '\n';

    report(name, nearlyEqual(actual, expected),
           passedCount, totalCount);
}

Session makeSession(int views, int picks,
                    int returns, int purchases) {
    Session s;
    s.views = views;
    s.picks = picks;
    s.returns = returns;
    s.purchases = purchases;
    return s;
}

void printTotals(const Totals& t) {
    cout << "views=" << t.views
         << ", picks=" << t.picks
         << ", returns=" << t.returns
         << ", purchases=" << t.purchases
         << ", buyers=" << t.buyers
         << ", sessions=" << t.sessions
         << ", viewToPick=" << t.viewToPick
         << ", pickToPurchase=" << t.pickToPurchase
         << ", conversion=" << t.conversion << '\n';
}

void checkTotals(const string& name, const Totals& actual,
                 int views, int picks, int returns,
                 int purchases, int buyers, int sessions,
                 double viewToPick, double pickToPurchase,
                 double conversion,
                 int& passedCount, int& totalCount) {
    Totals expected;
    expected.views = views;
    expected.picks = picks;
    expected.returns = returns;
    expected.purchases = purchases;
    expected.buyers = buyers;
    expected.sessions = sessions;
    expected.viewToPick = viewToPick;
    expected.pickToPurchase = pickToPurchase;
    expected.conversion = conversion;

    bool passed =
        actual.views == expected.views &&
        actual.picks == expected.picks &&
        actual.returns == expected.returns &&
        actual.purchases == expected.purchases &&
        actual.buyers == expected.buyers &&
        actual.sessions == expected.sessions &&
        nearlyEqual(actual.viewToPick, expected.viewToPick) &&
        nearlyEqual(actual.pickToPurchase, expected.pickToPurchase) &&
        nearlyEqual(actual.conversion, expected.conversion);

    report(name, passed, passedCount, totalCount);

    cout << "  Expected: ";
    printTotals(expected);
    cout << "  Actual:   ";
    printTotals(actual);
}

int main() {
    int passedCount = 0;
    int totalCount = 0;

    cout << fixed << setprecision(6);

    // Tests 01-06: percent.
    checkPercent("T08-01: zero divided by zero",
                 0, 0, 0.0, passedCount, totalCount);

    checkPercent("T08-02: nonzero numerator, zero denominator",
                 5, 0, 0.0, passedCount, totalCount);

    checkPercent("T08-03: zero numerator",
                 0, 5, 0.0, passedCount, totalCount);

    checkPercent("T08-04: fractional percentage",
                 1, 3, 33.333333333333336,
                 passedCount, totalCount);

    checkPercent("T08-05: exactly 100 percent",
                 4, 4, 100.0, passedCount, totalCount);

    checkPercent("T08-06: percentage above 100",
                 3, 2, 150.0, passedCount, totalCount);

    vector<Session> sessions;
    Totals t;

    // Test 07: no sessions.
    computeTotals(sessions, t);
    checkTotals("T08-07: empty session list", t,
                0, 0, 0, 0, 0, 0,
                0.0, 0.0, 0.0,
                passedCount, totalCount);

    // Test 08: a session with no shopping events still counts.
    sessions.push_back(makeSession(0, 0, 0, 0));
    computeTotals(sessions, t);
    checkTotals("T08-08: one inactive session", t,
                0, 0, 0, 0, 0, 1,
                0.0, 0.0, 0.0,
                passedCount, totalCount);

    // Test 09: several purchases in one session = one buyer.
    sessions.clear();
    sessions.push_back(makeSession(8, 4, 1, 2));
    computeTotals(sessions, t);
    checkTotals("T08-09: multiple purchases, one buyer", t,
                8, 4, 1, 2, 1, 1,
                50.0, 50.0, 100.0,
                passedCount, totalCount);

    // Test 10: combine four different sessions.
    sessions.clear();
    sessions.push_back(makeSession(4, 2, 1, 1));
    sessions.push_back(makeSession(2, 1, 0, 1));
    sessions.push_back(makeSession(1, 0, 0, 0));
    sessions.push_back(makeSession(0, 0, 0, 0));
    computeTotals(sessions, t);
    checkTotals("T08-10: mixed sessions and aggregate rates", t,
                7, 3, 1, 2, 2, 4,
                42.857142857142854, 66.66666666666667, 50.0,
                passedCount, totalCount);

    // Test 11: calling again must not double the totals.
    computeTotals(sessions, t);
    checkTotals("T08-11: repeated call resets totals", t,
                7, 3, 1, 2, 2, 4,
                42.857142857142854, 66.66666666666667, 50.0,
                passedCount, totalCount);

    // Test 12: an empty input must clear previous results.
    sessions.clear();
    computeTotals(sessions, t);
    checkTotals("T08-12: empty input clears old results", t,
                0, 0, 0, 0, 0, 0,
                0.0, 0.0, 0.0,
                passedCount, totalCount);

    // Test 13: protect both event-rate denominators.
    sessions.push_back(makeSession(0, 0, 0, 1));
    computeTotals(sessions, t);
    checkTotals("T08-13: purchases with zero views and picks", t,
                0, 0, 0, 1, 1, 1,
                0.0, 0.0, 100.0,
                passedCount, totalCount);

    // Test 14: returns are counted separately, not subtracted.
    sessions.clear();
    sessions.push_back(makeSession(2, 3, 2, 4));
    computeTotals(sessions, t);
    checkTotals("T08-14: returns and rates above 100", t,
                2, 3, 2, 4, 1, 1,
                150.0, 133.33333333333334, 100.0,
                passedCount, totalCount);

    // Test 15: T08 does not filter sessions by dwell time.
    sessions.clear();

    Session missingTime = makeSession(2, 1, 0, 1);
    // enter and exit remain -1.

    Session invalidTime = makeSession(2, 1, 0, 0);
    invalidTime.enter = 600;
    invalidTime.exit = 500;

    sessions.push_back(missingTime);
    sessions.push_back(invalidTime);
    computeTotals(sessions, t);
    checkTotals("T08-15: include sessions regardless of timestamps", t,
                4, 2, 0, 1, 1, 2,
                50.0, 50.0, 50.0,
                passedCount, totalCount);

    cout << "\nResult: " << passedCount << "/"
         << totalCount << " tests passed\n";

    if (passedCount == totalCount) {
        return 0;
    }
    return 1;
}
