#include <iostream>
#include <string>
#include <vector>

// Rename the application's main so this file can have its own main.
#define main project_main
#include "../src/main.cpp"
#undef main

int passed = 0;
int total = 0;

void check(const string& id, const string& what, bool ok) {
    total = total + 1;
    if (ok) {
        passed = passed + 1;
    }
    cout << (ok ? "PASS " : "FAIL ") << id << "  " << what << endl;
}

int findSession(const vector<Session>& sessions, const string& id) {
    int i = 0;
    while (i < (int)sessions.size()) {
        if (sessions[i].id == id) {
            return i;
        }
        i = i + 1;
    }
    return -1;
}

// The helpers below return false (FAIL) when the session is missing,
// so the tests never read full[-1].
bool hasNoExit(const vector<Session>& s, const string& id) {
    int i = findSession(s, id);
    if (i == -1) {
        return false;
    }
    return s[i].enter != -1 && s[i].exit == -1;
}

bool hasNoEnter(const vector<Session>& s, const string& id) {
    int i = findSession(s, id);
    if (i == -1) {
        return false;
    }
    return s[i].enter == -1;
}

bool sameSession(const vector<Session>& s, const string& id, int enter, int exit,
                 int views, int picks, int returns, int purchases) {
    int i = findSession(s, id);
    if (i == -1) {
        return false;
    }
    return s[i].enter == enter && s[i].exit == exit && s[i].views == views &&
           s[i].picks == picks && s[i].returns == returns && s[i].purchases == purchases;
}

int main() {
    // isValidEvent
    check("T05-01", "isValidEvent: 6 valid events", isValidEvent("ENTER") && isValidEvent("VIEW") &&
          isValidEvent("PICK") && isValidEvent("RETURN") && isValidEvent("PURCHASE") && isValidEvent("EXIT"));
    check("T05-02", "isValidEvent: SCAN is rejected", !isValidEvent("SCAN"));
    check("T05-03", "isValidEvent: lower case enter is rejected", !isValidEvent("enter"));

    // checkEventLine (uses the products of data/sample)
    vector<Product> products;
    loadProducts("data/sample/products.csv", products);
    sortProducts(products);
    int minutes = -1;
    string error = "";

    check("T05-04", "checkEventLine: ENTER with product '-' is valid, 10:01 -> 601",
          checkEventLine(splitCsv("ANON-1,10:01,ENTER,-"), products, minutes, error) && minutes == 601);
    check("T05-05", "checkEventLine: VIEW P001 is valid",
          checkEventLine(splitCsv("ANON-1,10:03,VIEW,P001"), products, minutes, error));
    check("T05-06", "checkEventLine: 3 columns -> expected 4 columns",
          !checkEventLine(splitCsv("ANON-1,10:03,VIEW"), products, minutes, error) && error == "expected 4 columns");
    check("T05-07", "checkEventLine: empty session_id",
          !checkEventLine(splitCsv(",10:03,VIEW,P001"), products, minutes, error) && error == "missing session_id");
    check("T05-08", "checkEventLine: SCAN -> unknown event SCAN",
          !checkEventLine(splitCsv("ANON-9002,12:00,SCAN,P001"), products, minutes, error) && error == "unknown event SCAN");
    check("T05-09", "checkEventLine: 25:61 -> error from toMinutes",
          !checkEventLine(splitCsv("ANON-9004,25:61,VIEW,P001"), products, minutes, error) && error == "Hour must be between 00 and 23");
    check("T05-10", "checkEventLine: PICK with '-' -> missing product_id for PICK",
          !checkEventLine(splitCsv("ANON-9006,12:05,PICK,-"), products, minutes, error) && error == "missing product_id for PICK");
    check("T05-11", "checkEventLine: P999 -> unknown product_id P999",
          !checkEventLine(splitCsv("ANON-9003,12:01,VIEW,P999"), products, minutes, error) && error == "unknown product_id P999");

    // loadEvents on data/sample: compare with the sample output in section 6 of the brief
    vector<Session> sessions;
    vector<Interest> interests;
    check("T05-12", "loadEvents: missing file returns false",
          !loadEvents("data/not_found/customer_events.csv", products, sessions, interests));
    check("T05-13", "loadEvents sample: 4 sessions",
          loadEvents("data/sample/customer_events.csv", products, sessions, interests) && sessions.size() == 4);
    check("T05-14", "sample ANON-8821: 10:01-10:16, V3 K2 R1 B1", sameSession(sessions, "ANON-8821", 601, 616, 3, 2, 1, 1));
    check("T05-15", "sample ANON-8822: 10:20-10:31, V2 K0 R0 B0", sameSession(sessions, "ANON-8822", 620, 631, 2, 0, 0, 0));
    check("T05-16", "sample ANON-8823: 11:02-11:15, V1 K1 R0 B1", sameSession(sessions, "ANON-8823", 662, 675, 1, 1, 0, 1));
    check("T05-17", "sample ANON-8824: 11:40-11:48, V1 K0 R0 B0", sameSession(sessions, "ANON-8824", 700, 708, 1, 0, 0, 0));

    // loadEvents on data/full
    vector<Product> fullProducts;
    loadProducts("data/full/products.csv", fullProducts);
    sortProducts(fullProducts);
    vector<Session> full;
    loadEvents("data/full/customer_events.csv", fullProducts, full, interests);
    check("T05-18", "full: interleaved lines grouped into 120 sessions (TC02)", full.size() == 120);
    check("T05-19", "full: ANON-9013, 9047, 9088 have no EXIT (TC03)",
          hasNoExit(full, "ANON-9013") && hasNoExit(full, "ANON-9047") && hasNoExit(full, "ANON-9088"));
    check("T05-20", "full: ANON-9060 has no ENTER (TC03)", hasNoEnter(full, "ANON-9060"));
    check("T05-21", "full: ANON-9005, 9071 enter and exit with zero counts (TC06)",
          sameSession(full, "ANON-9005", 695, 697, 0, 0, 0, 0) && sameSession(full, "ANON-9071", 1082, 1083, 0, 0, 0, 0));

    // edge data
    vector<Session> empty;
    check("T05-22", "edge/empty: header only -> 0 sessions, no crash (TC05)",
          loadEvents("data/edge/empty/customer_events.csv", products, empty, interests) && empty.size() == 0);

    cout << endl << "Result: " << passed << "/" << total << " tests passed" << endl;
    if (passed != total) {
        return 1;
    }
    return 0;
}
