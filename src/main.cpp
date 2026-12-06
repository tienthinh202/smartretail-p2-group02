#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <filesystem>

using namespace std;

// Each member writes only inside their own section.
// Function names and parameters follow docs/flowcharts/00-thiet-ke-chung.md

// ===== T03 – structs + function prototypes (Trien) =====
struct Product {
    string id;
    string name;
    string category;
    string brand;
    string price;
    string rating;
};

struct Session {
    string id;
    int enter = -1;
    int exit = -1;
    int views = 0;
    int picks = 0;
    int returns = 0;
    int purchases = 0;
    vector<string> viewed;
    vector<string> picked;
    vector<string> returned;
    vector<string> bought;
};

struct Interest {
    string productId;
    int views = 0;
    int picks = 0;
    int returns = 0;
    int purchases = 0;
    int score = 0;
};

struct Totals {
    int views = 0;
    int picks = 0;
    int returns = 0;
    int purchases = 0;
    int buyers = 0;
    int sessions = 0;
    double viewToPick = 0.0;
    double pickToPurchase = 0.0;
    double conversion = 0.0;
};

bool toMinutes(const string& text, int& minutes, string& error);
vector<string> splitCsv(const string& line);
bool containsProduct(const vector<Product>& products, const string& id);
bool loadProducts(const string& path, vector<Product>& products);
void sortProducts(vector<Product>& products);
int binarySearch(const vector<Product>& products, const string& id, int lo, int hi);
int findProduct(const vector<Product>& products, const string& id);
bool isValidEvent(const string& ev);
bool checkEventLine(const vector<string>& f, const vector<Product>& products, int& minutes, string& error);
bool loadEvents(const string& path, const vector<Product>& products, vector<Session>& sessions, vector<Interest>& interests);
int findOrCreateSession(vector<Session>& sessions, const string& id);
void applyEvent(Session& s, const string& ev, int minutes, const string& pid);
int dwellTime(const Session& s);
double averageDwell(const vector<Session>& sessions, int& excluded);
double percent(int a, int b);
void computeTotals(const vector<Session>& sessions, Totals& t);
int findOrCreateInterest(vector<Interest>& interests, const string& pid);
void addInterest(vector<Interest>& interests, const string& pid, const string& ev);
bool comesBefore(const Interest& a, const Interest& b);
void sortInterest(vector<Interest>& v);
void printSessionTable(const vector<Session>& sessions);
void printTotals(const Totals& t, double avg, int excluded);
string joinList(const vector<string>& list);
void printSessionDetail(const vector<Session>& sessions);
string explainInterest(const Interest& it);
void printInterest(const vector<Interest>& interests, const vector<Product>& products);
void printReport(const vector<Session>& sessions, const Totals& t, double avg, int excluded, const vector<Interest>& interests, const vector<Product>& products);
bool exportCsv(const string& path, const vector<Session>& sessions);
bool isInputFile(const string& folder, const string& exportPath);

// ===== T02 – toMinutes (Yen) =====
bool toMinutes(const string& text, int& minutes, string& error) {
    if (text.length() != 5) {
        error = "Time must contain exactly 5 characters";
        return false;
    }

    if (text[2] != ':') {
        error = "Time must use HH:MM format";
        return false;
    }

        int i = 0;
    while (i <= 4) {
        if (i != 2) {
            if (text[i] < '0' || text[i] > '9') {
                error = "Hour and minute must contain only digits";
                return false;
            }
        }
        i = i + 1;
    }
    string hourText = text.substr(0,2);
    string minuteText = text.substr(3,2);

    int hour = (hourText[0] - '0') * 10 + (hourText[1] - '0'); // - '0': turn a digit character to a number: '0' start with 48, cont, ex: '5' is 53, 53 - 48 is exactly 5, if it dont have - '0' the number will be 53.
    int minute = (minuteText[0] - '0') * 10 + (minuteText[1] - '0');

        if (hour > 23) {
        error = "Hour must be between 00 and 23";
        return false;
    }

        if (minute > 59) {
        error = "Minute must be between 00 and 59";
        return false;
    }

    minutes = hour * 60 + minute;
    error = "";
    return true;
}


// ===== T03 – splitCsv, loadProducts (Trien) =====
vector<string> splitCsv(const string& line) {
    vector<string> fields;
    string field = "";
    int i = 0;
    while (i < (int)line.length()) {
        if (line[i] == ',') {
            fields.push_back(field);
            field = "";
        } else if (line[i] != '\r') {
            field = field + line[i];
        }
        i = i + 1;
    }
    fields.push_back(field);
    return fields;
}

bool containsProduct(const vector<Product>& products, const string& id) {
    int i = 0;
    while (i < (int)products.size()) {
        if (products[i].id == id) {
            return true;
        }
        i = i + 1;
    }
    return false;
}
bool loadProducts(const string& path, vector<Product>& products) {
    ifstream fin(path);
    if (!fin) {
        cerr << "Error: cannot open " << path << endl;
        return false;
    }

    string line;
    getline(fin, line); // skip header
    int lineNo = 1;

    while (getline(fin, line)) {
        lineNo = lineNo + 1;
        if (line != "" && line != "\r") {
            vector<string> fields = splitCsv(line);

            if (fields.size() != 6) {
                cerr << "Warning: products.csv line " << lineNo << ": expected 6 columns, found " << fields.size() << " -> skipped" << endl;
            } else if (containsProduct(products, fields[0])) {
                cerr << "Warning: products.csv line " << lineNo << ": duplicate product_id " << fields[0] << " -> skipped" << endl;
            } else {
                Product p;
                p.id = fields[0];
                p.name = fields[1];
                p.category = fields[2];
                p.brand = fields[3];
                p.price = fields[4];
                p.rating = fields[5];
                products.push_back(p);
            }
        }
    }
    return true;
}

// ===== T04 – sortProducts, binarySearch, findProduct (Tram) =====
void sortProducts(vector<Product>& products) {
    int i = 1;
    while (i < (int)products.size()){
        Product key = products[i];
        int j = i - 1;
        while (j >=0 && products[j].id > key.id) {
            products[j + 1]= products[j];
            j = j - 1;
        }
        products [j +1] = key;
        i = i + 1;
    }
}

int binarySearch(const vector<Product>& products, const string& id, int lo, int hi) {
    if (lo > hi) {
        return -1;
    }
    int mid = lo + (hi - lo) / 2;
    if (products[mid].id == id) {
        return mid;
    }
    int r;
    if (products[mid].id < id) {
        r = binarySearch(products, id, mid + 1, hi);
    } else {
        r = binarySearch(products, id, lo, mid - 1);
    }
    return r;
}

int findProduct(const vector<Product>& products, const string& id) {
    int r= binarySearch(products, id, 0, (int)products.size() - 1);
    return r;
}

// ===== T05 – isValidEvent, checkEventLine, loadEvents (Trien) =====
bool isValidEvent(const string& ev) {
    if (ev == "ENTER" || ev == "VIEW" || ev == "PICK" ||
        ev == "RETURN" || ev == "PURCHASE" || ev == "EXIT") {
        return true;
    }
    return false;
}

bool checkEventLine(const vector<string>& f, const vector<Product>& products, int& minutes, string& error) {
    if (f.size() != 4) {
        error = "expected 4 columns";
        return false;
    }
    if (f[0] == "") {
        error = "missing session_id";
        return false;
    }
    if (!isValidEvent(f[2])) {
        error = "unknown event " + f[2];
        return false;
    }
    if (!toMinutes(f[1], minutes, error)) {
        return false;
    }
    if (f[2] == "ENTER" || f[2] == "EXIT") {
        return true;
    }
    if (f[3] == "" || f[3] == "-") {
        error = "missing product_id for " + f[2];
        return false;
    }
    if (findProduct(products, f[3]) == -1) {
        error = "unknown product_id " + f[3];
        return false;
    }
    return true;
}

bool loadEvents(const string& path, const vector<Product>& products, vector<Session>& sessions, vector<Interest>& interests) {
    ifstream fin(path);
    if (!fin) {
        cerr << "Error: cannot open " << path << endl;
        return false;
    }

    string line;
    getline(fin, line); // skip header
    int lineNo = 1;

    while (getline(fin, line)) {
        lineNo = lineNo + 1;
        if (line != "" && line != "\r") {
            vector<string> fields = splitCsv(line);
            int minutes = -1;
            string error = "";

            if (!checkEventLine(fields, products, minutes, error)) {
                cerr << "Warning: customer_events.csv line " << lineNo << ": " << error << " -> skipped" << endl;
            } else {
                int idx = findOrCreateSession(sessions, fields[0]);
                applyEvent(sessions[idx], fields[2], minutes, fields[3]);
                addInterest(interests, fields[3], fields[2]);
            }
        }
    }
    return true;
}
// ===== T06 – findOrCreateSession, applyEvent (Kien) =====
int findOrCreateSession(vector<Session>& sessions,
    const string& id) {
        int i =0;

        while (i < (int)sessions.size()) {
            if (sessions[i].id == id) {
                return i;
            }
            i = i + 1;
        }

        Session s;
        s.id = id;
        sessions.push_back(s);

        return (int)sessions.size() -1;
    }   

    void applyEvent(Session& s, const string& ev, int minutes, const string& pid) {
        if (ev == "ENTER") {
            s.enter = minutes;
        } else if (ev == "EXIT") {
            s.exit = minutes;
        } else if (ev == "VIEW") {
            s.views = s.views + 1;
            s.viewed.push_back(pid);
        } else if (ev == "PICK") {
            s.picks = s.picks + 1; 
            s.picked.push_back(pid);
        } else if (ev == "RETURN") {
            s.returns = s.returns + 1;
            s.returned.push_back(pid);
        } else if (ev == "PURCHASE") {
            s.purchases = s.purchases + 1;
            s.bought.push_back(pid);
        }
    }
// ===== T07 – dwellTime, averageDwell (Kien) =====
int dwellTime(const Session& s) {
    if (s.enter == -1 || s.exit == -1) {
        return -1;                          // ENTER or EXIT was never seen
    }
    if (s.exit < s.enter) {
        return -1;                          // EXIT before ENTER
    }
    return s.exit - s.enter;
}

double averageDwell(const vector<Session>& sessions, int& excluded) {
    int sum = 0;
    int count = 0;
    excluded = 0;
    int i = 0;

    while (i < (int)sessions.size()) {
        int d = dwellTime(sessions[i]);
        if (d == -1) {
            excluded = excluded + 1;        // not counted in the average
        } else {
            sum = sum + d;
            count = count + 1;
        }
        i = i + 1;
    }

    if (count == 0) {
        return -1.0;                        // no valid session
    }
    return (double)sum / count;
}
// ===== T08 – percent, computeTotals (Yen) =====
double percent(int a, int b) {
    if (b == 0) {
        return 0.0;
    }

    return 100.0 * a / b;
}

void computeTotals(const vector<Session>& sessions, Totals& t) {
    t.views = 0;
    t.picks = 0;
    t.returns = 0;
    t.purchases = 0;
    t.buyers = 0;
    t.sessions = static_cast<int>(sessions.size());
    t.viewToPick = 0.0;
    t.pickToPurchase = 0.0;
    t.conversion = 0.0;

    size_t i = 0;
    while (i < sessions.size()) {
        t.views = t.views + sessions[i].views;
        t.picks = t.picks + sessions[i].picks;
        t.returns = t.returns + sessions[i].returns;
        t.purchases = t.purchases + sessions[i].purchases;

        if (sessions[i].purchases > 0) {
            t.buyers = t.buyers + 1;
        }

        i = i + 1;
    }

    t.viewToPick = percent(t.picks, t.views);
    t.pickToPurchase = percent(t.purchases, t.picks);
    t.conversion = percent(t.buyers, t.sessions);

    return;
}

// ===== T09 – findOrCreateInterest, addInterest (Kien) =====
int findOrCreateInterest(vector<Interest>& interests, const string& pid) {
    int i = 0;

    while (i < (int)interests.size()) {
        if (interests[i].productId == pid) {
            return i;                       // product already has a row
        }
        i = i + 1;
    }

    Interest it;                            // not found: create a new row
    it.productId = pid;
    interests.push_back(it);

    return (int)interests.size() - 1;       // index of the new row
}

void addInterest(vector<Interest>& interests, const string& pid, const string& ev) {
    if (ev != "VIEW" && ev != "PICK" && ev != "RETURN" && ev != "PURCHASE") {
        return;                             // ENTER / EXIT have no product
    }

    int idx = findOrCreateInterest(interests, pid);

    if (ev == "VIEW") {
        interests[idx].views = interests[idx].views + 1;
        interests[idx].score = interests[idx].score + 1;
    } else if (ev == "PICK") {
        interests[idx].picks = interests[idx].picks + 1;
        interests[idx].score = interests[idx].score + 3;
    } else if (ev == "RETURN") {
        interests[idx].returns = interests[idx].returns + 1;
        interests[idx].score = interests[idx].score - 1;
    } else if (ev == "PURCHASE") {
        interests[idx].purchases = interests[idx].purchases + 1;
        interests[idx].score = interests[idx].score + 5;
    }
}

// ===== T10 – comesBefore, sortInterest (Tram) =====
bool comesBefore(const Interest& a, const Interest& b){
    if (a.score != b.score) {
        return a.score > b.score;
    }
    return a.productId < b.productId;
}

void sortInterest(vector<Interest>& v) {
    int n = (int)v.size();
    int i = 0;
    while (i < n - 1) {
        int best = i;
        int j = i + 1;
        while (j < n) {
            if (comesBefore(v[j], v[best])) {
                best = j;
            }
            j = j + 1;
        }
        if (best != i) {
            Interest temp = v[i];
            v[i] = v[best];
            v[best] = temp;
        }
        i = i + 1;
    }
}

// ===== T11 – printSessionTable, printTotals (Yen) =====
void printSessionTable(const vector<Session>& sessions) {
    cout << "STORE JOURNEY REPORT  (" << sessions.size() << " sessions)" << endl;
    cout << "--------------------------------" << endl;
    cout << left << setw(13) << "Session" << setw(10) << "Dwell"
         << right << setw(4) << "View" << setw(6) << "Pick"
         << setw(8) << "Return" << setw(10) << "Purchase" << endl;

    int i = 0;
    while (i < (int)sessions.size()) {
        int dwell = dwellTime(sessions[i]);
        string dwellText;

        if (dwell == -1) {
            dwellText = "n/a";
        } else {
            dwellText = to_string(dwell) + " min";
        }

        cout << left << setw(13) << sessions[i].id << setw(10) << dwellText
             << right << setw(4) << sessions[i].views << setw(6) << sessions[i].picks
             << setw(8) << sessions[i].returns << setw(10) << sessions[i].purchases << endl;

        i = i + 1;
    }
}

void printTotals(const Totals& t, double avg, int excluded) {
    cout << fixed << setprecision(2);

    cout << "TOTALS" << endl;
    cout << "Views: " << t.views << "   Picks: " << t.picks
         << "   Returns: " << t.returns << "   Purchases: " << t.purchases << endl;

    if (avg < 0) {
        cout << "Average dwell time      : n/a"
             << "  (excluded: " << excluded << ")" << endl;
    } else {
        cout << "Average dwell time      : " << avg << " min"
             << "  (excluded: " << excluded << ")" << endl;
    }

    cout << "View-to-Pick conversion : " << t.viewToPick << "%" << endl;
    cout << "Pick-to-Purchase        : " << t.pickToPurchase << "%" << endl;
    cout << "Store conversion rate   : " << t.conversion << "%" << endl;
    cout << "Buyers / sessions       : " << t.buyers << " / " << t.sessions << endl;
}

// ===== T12 – joinList, printSessionDetail, explainInterest, printInterest, printReport (Tram) =====
string joinList(const vector<string>& list) {
    if (list.empty()) {
        return "-";
    }
    string result = list[0];
    int i = 1;
    while (i < (int)list.size()) {
        result = result + ", " + list[i];
        i = i + 1;
    }
    return result;
}

void printSessionDetail(const vector<Session>& sessions) {
    cout << "Session detail" << endl;
    int i = 0;
    while (i < (int)sessions.size()) {
        cout << "Session " << sessions[i].id << endl;
        cout << "  Viewed:   " << joinList(sessions[i].viewed) << endl;
        cout << "  Picked:   " << joinList(sessions[i].picked) << endl;
        cout << "  Returned: " << joinList(sessions[i].returned) << endl;
        cout << "  Bought:   " << joinList(sessions[i].bought) << endl;
        i = i + 1;
    }
}

string explainInterest(const Interest& it) {
    return to_string(it.views) + " view x1 + " + to_string(it.picks) + " pick x3 - " + to_string(it.returns) + " return x1 + " + to_string(it.purchases) + " purchase x5 = " + to_string(it.score);
}

void printInterest(const vector<Interest>& interests, const vector<Product>& products) {
    cout << "Interest score" << endl;
    if (interests.empty()) {
        cout << "No interest data" << endl;
        return;
    }
    int i = 0;
    while (i < (int)interests.size()) {
        int pos = findProduct(products, interests[i].productId);
        string name = "-";
        if (pos != -1) {
            name = products[pos].name;
        }
        cout << interests[i].productId << " | " << name << " | " << interests[i].score << " | " << explainInterest(interests[i]) << endl;
        i = i + 1;
    }
    int top = findProduct(products, interests[0].productId);
    string topName = "-";
    if (top != -1) {
        topName = products[top].name;
    }
    cout << "Strongest interest: " << interests[0].productId << " - " << topName << " (score " << interests[0].score << ")" << endl;
}

void printReport(const vector<Session>& sessions, const Totals& t, double avg, int excluded, const vector<Interest>& interests, const vector<Product>& products) {
    printSessionTable(sessions);
    cout << endl;
    printTotals(t, avg, excluded);
    cout << endl;
    printSessionDetail(sessions);
    cout << endl;
    printInterest(interests, products);
}

// ===== T13 – exportCsv, isInputFile (Trien) =====
bool isInputFile(const string& folder, const string& exportPath) {
    string name = exportPath.substr(exportPath.find_last_of("/\\") + 1);
    // Windows ignores trailing dots and spaces in a file name
    while (name != "" && (name[name.length() - 1] == '.' || name[name.length() - 1] == ' ')) {
        name = name.substr(0, name.length() - 1);
    }
    // Windows ignores letter case: compare in lower case
    int i = 0;
    while (i < (int)name.length()) {
        if (name[i] >= 'A' && name[i] <= 'Z') {
            name[i] = name[i] - 'A' + 'a';
        }
        i = i + 1;
    }
    if (name == "products.csv" || name == "customer_events.csv" || name == "identity_links.csv") {
        return true;
    }
    // Same file reached by another name (short 8.3 name, link, ...)
    error_code ec;
    if (filesystem::equivalent(exportPath, folder + "/products.csv", ec)) {
        return true;
    }
    if (filesystem::equivalent(exportPath, folder + "/customer_events.csv", ec)) {
        return true;
    }
    return false;
}

bool exportCsv(const string& path, const vector<Session>& sessions) {
    ofstream fout(path);
    if (!fout) {
        cerr << "Error: cannot write " << path << endl;
        return false;
    }

    fout << "session_id,dwell_min,view,pick,return,purchase" << endl;
    int i = 0;
    while (i < (int)sessions.size()) {
        int dwell = dwellTime(sessions[i]);
        fout << sessions[i].id << ",";
        if (dwell != -1) {
            fout << dwell;                  // n/a leaves dwell_min empty
        }
        fout << "," << sessions[i].views << "," << sessions[i].picks
             << "," << sessions[i].returns << "," << sessions[i].purchases << endl;
        i = i + 1;
    }
    fout.close();
    if (fout.fail()) {
        cerr << "Error: failed while writing " << path << endl;
        return false;
    }
    return true;
}

// ===== T03 – main (Trien) =====
int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Usage: p2 <data_folder> [--export <file.csv>]" << endl;
        return 1;
    }

    string folder = argv[1];
    string exportPath = "";
    if (argc > 2) {
        if (argc != 4 || string(argv[2]) != "--export" || string(argv[3]) == "") {
            cerr << "Usage: p2 <data_folder> [--export <file.csv>]" << endl;
            return 1;
        }
        exportPath = argv[3];
        if (isInputFile(folder, exportPath)) {
            cerr << "Error: --export must not overwrite an input file: " << exportPath << endl;
            return 1;
        }
    }

    vector<Product> products;

    bool ok = loadProducts(folder + "/products.csv", products);
    if (!ok) {
        return 1;
    }

    sortProducts(products);
    vector<Session> sessions;
    vector<Interest> interests;
    ok = loadEvents(folder + "/customer_events.csv", products, sessions, interests);
    if (!ok) {
        return 1;
    }

    Totals totals;
    computeTotals(sessions, totals);

    int excluded = 0;
    double avg = averageDwell(sessions, excluded);
    sortInterest(interests);
    printReport(sessions, totals, avg, excluded, interests, products);

    if (exportPath != "") {
        ok = exportCsv(exportPath, sessions);
        if (!ok) {
            return 1;
        }
    }
    return 0;
}
