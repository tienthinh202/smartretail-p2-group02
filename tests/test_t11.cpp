#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Reuse the project code without running its main().
#define main smartretail_main
#include "../src/main.cpp"
#undef main

using namespace std;

string captureSessionTable(const vector<Session>& sessions) {
    ostringstream output;
    streambuf* oldBuffer = cout.rdbuf(output.rdbuf());
    ios::fmtflags oldFlags = cout.flags();
    streamsize oldPrecision = cout.precision();
    char oldFill = cout.fill();

    printSessionTable(sessions);

    cout.rdbuf(oldBuffer);
    cout.flags(oldFlags);
    cout.precision(oldPrecision);
    cout.fill(oldFill);

    return output.str();
}

string captureTotals(const Totals& totals, double avg, int excluded) {
    ostringstream output;
    streambuf* oldBuffer = cout.rdbuf(output.rdbuf());
    ios::fmtflags oldFlags = cout.flags();
    streamsize oldPrecision = cout.precision();
    char oldFill = cout.fill();

    printTotals(totals, avg, excluded);

    cout.rdbuf(oldBuffer);
    cout.flags(oldFlags);
    cout.precision(oldPrecision);
    cout.fill(oldFill);

    return output.str();
}

void check(const string& name, const string& input,
           const string& expected, const string& actual,
           int& passed, int& total) {
    total = total + 1;
    bool ok = (expected == actual);

    if (ok) {
        passed = passed + 1;
    }

    cout << name << " | " << (ok ? "PASS" : "FAIL") << '\n';
    cout << "Input: " << input << '\n';
    cout << "Expected:\n" << expected;
    cout << "Actual:\n" << actual;
    cout << "--------------------\n";
}

int main() {
    int passed = 0;
    int total = 0;

    const string columns =
        "Session      Dwell     View  Pick  Return  Purchase\n";

    vector<Session> sessions;

    check(
        "T11-01: empty session table",
        "sessions = []",
        "STORE JOURNEY REPORT  (0 sessions)\n"
        "--------------------------------\n" + columns,
        captureSessionTable(sessions),
        passed, total
    );

    Session valid{};
    valid.id = "ANON-8821";
    valid.enter = 600;
    valid.exit = 615;
    valid.views = 3;
    valid.picks = 2;
    valid.returns = 1;
    valid.purchases = 1;
    sessions.push_back(valid);

    check(
        "T11-02: valid dwell and aligned counters",
        "id=ANON-8821, enter=600, exit=615, counts=(3,2,1,1)",
        "STORE JOURNEY REPORT  (1 sessions)\n"
        "--------------------------------\n" + columns +
        "ANON-8821    15 min       3     2       1         1\n",
        captureSessionTable(sessions),
        passed, total
    );

    Session missing{};
    missing.id = "ANON-8822";
    missing.enter = -1;
    missing.exit = -1;
    sessions.clear();
    sessions.push_back(missing);

    check(
        "T11-03: missing timestamps",
        "id=ANON-8822, enter=-1, exit=-1, all counters=0",
        "STORE JOURNEY REPORT  (1 sessions)\n"
        "--------------------------------\n" + columns +
        "ANON-8822    n/a          0     0       0         0\n",
        captureSessionTable(sessions),
        passed, total
    );

    Session reversed = missing;
    reversed.enter = 615;
    reversed.exit = 600;
    sessions.clear();
    sessions.push_back(reversed);

    check(
        "T11-04: exit before enter",
        "id=ANON-8822, enter=615, exit=600, all counters=0",
        "STORE JOURNEY REPORT  (1 sessions)\n"
        "--------------------------------\n" + columns +
        "ANON-8822    n/a          0     0       0         0\n",
        captureSessionTable(sessions),
        passed, total
    );

    Session zero = missing;
    zero.enter = 600;
    zero.exit = 600;
    sessions.clear();
    sessions.push_back(valid);
    sessions.push_back(zero);

    check(
        "T11-05: preserve row order and display zero dwell",
        "ANON-8821: 15 minutes; ANON-8822: 0 minutes",
        "STORE JOURNEY REPORT  (2 sessions)\n"
        "--------------------------------\n" + columns +
        "ANON-8821    15 min       3     2       1         1\n"
        "ANON-8822    0 min        0     0       0         0\n",
        captureSessionTable(sessions),
        passed, total
    );

    Totals sample{};
    sample.views = 7;
    sample.picks = 3;
    sample.returns = 1;
    sample.purchases = 2;
    sample.buyers = 2;
    sample.sessions = 4;
    sample.viewToPick = 300.0 / 7.0;
    sample.pickToPurchase = 200.0 / 3.0;
    sample.conversion = 50.0;

    check(
        "T11-06: totals and rounding to two decimal places",
        "counts=(7,3,1,2), buyers=2, sessions=4, avg=11.75, excluded=0",
        "TOTALS\n"
        "Views: 7   Picks: 3   Returns: 1   Purchases: 2\n"
        "Average dwell time      : 11.75 min  (excluded: 0)\n"
        "View-to-Pick conversion : 42.86%\n"
        "Pick-to-Purchase        : 66.67%\n"
        "Store conversion rate   : 50.00%\n"
        "Buyers / sessions       : 2 / 4\n",
        captureTotals(sample, 11.75, 0),
        passed, total
    );

    Totals empty{};

    check(
        "T11-07: empty totals and unavailable average",
        "all totals=0, avg=-1.0, excluded=0",
        "TOTALS\n"
        "Views: 0   Picks: 0   Returns: 0   Purchases: 0\n"
        "Average dwell time      : n/a  (excluded: 0)\n"
        "View-to-Pick conversion : 0.00%\n"
        "Pick-to-Purchase        : 0.00%\n"
        "Store conversion rate   : 0.00%\n"
        "Buyers / sessions       : 0 / 0\n",
        captureTotals(empty, -1.0, 0),
        passed, total
    );

    Totals excludedTotals{};
    excludedTotals.sessions = 2;

    check(
        "T11-08: display excluded session count",
        "all event counters=0, sessions=2, avg=-1.0, excluded=2",
        "TOTALS\n"
        "Views: 0   Picks: 0   Returns: 0   Purchases: 0\n"
        "Average dwell time      : n/a  (excluded: 2)\n"
        "View-to-Pick conversion : 0.00%\n"
        "Pick-to-Purchase        : 0.00%\n"
        "Store conversion rate   : 0.00%\n"
        "Buyers / sessions       : 0 / 2\n",
        captureTotals(excludedTotals, -1.0, 2),
        passed, total
    );

    Totals high{};
    high.views = 2;
    high.picks = 3;
    high.returns = 2;
    high.purchases = 4;
    high.buyers = 1;
    high.sessions = 1;
    high.viewToPick = 150.0;
    high.pickToPurchase = 400.0 / 3.0;
    high.conversion = 100.0;

    check(
        "T11-09: zero average and rates above 100 percent",
        "counts=(2,3,2,4), buyers=1, sessions=1, avg=0.0, excluded=0",
        "TOTALS\n"
        "Views: 2   Picks: 3   Returns: 2   Purchases: 4\n"
        "Average dwell time      : 0.00 min  (excluded: 0)\n"
        "View-to-Pick conversion : 150.00%\n"
        "Pick-to-Purchase        : 133.33%\n"
        "Store conversion rate   : 100.00%\n"
        "Buyers / sessions       : 1 / 1\n",
        captureTotals(high, 0.0, 0),
        passed, total
    );

    Session s1{}; s1.id = "ANON-8821"; s1.enter = 601; s1.exit = 616;
    s1.views = 3; s1.picks = 2; s1.returns = 1; s1.purchases = 1;
    Session s2{}; s2.id = "ANON-8822"; s2.enter = 600; s2.exit = 611;
    s2.views = 2;
    Session s3{}; s3.id = "ANON-8823"; s3.enter = 600; s3.exit = 613;
    s3.views = 1; s3.picks = 1; s3.purchases = 1;
    Session s4{}; s4.id = "ANON-8824"; s4.enter = 600; s4.exit = 608;
    s4.views = 1;
    sessions.clear();
    sessions.push_back(s1);
    sessions.push_back(s2);
    sessions.push_back(s3);
    sessions.push_back(s4);

    check(
        "T11-10: four sessions from the brief sample",
        "ANON-8821..8824, dwell 15/11/13/8 min, counts as in brief section 6",
        "STORE JOURNEY REPORT  (4 sessions)\n"
        "--------------------------------\n" + columns +
        "ANON-8821    15 min       3     2       1         1\n"
        "ANON-8822    11 min       2     0       0         0\n"
        "ANON-8823    13 min       1     1       0         1\n"
        "ANON-8824    8 min        1     0       0         0\n",
        captureSessionTable(sessions),
        passed, total
    );

    cout << "Result: " << passed << "/" << total << " tests passed\n";
    return passed == total ? 0 : 1;
}
