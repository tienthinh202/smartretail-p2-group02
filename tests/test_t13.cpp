#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Reuse the project code without running its main().
#define main smartretail_main
#include "../src/main.cpp"
#undef main

using namespace std;

int passed = 0;
int total = 0;

void check(const string& id, const string& scenario, const string& expected, const string& actual) {
    total = total + 1;
    bool ok = (expected == actual);
    if (ok) {
        passed = passed + 1;
    }
    cout << id << " | " << (ok ? "PASS" : "FAIL") << " | " << scenario << '\n';
    if (!ok) {
        cout << "Expected:\n" << expected << "\nActual:\n" << actual << '\n';
    }
}

string readFile(const string& path) {
    ifstream fin(path);
    if (!fin) {
        return "<no file>";
    }
    stringstream buffer;
    buffer << fin.rdbuf();
    return buffer.str();
}

int countLines(const string& text) {
    int lines = 0;
    int i = 0;
    while (i < (int)text.length()) {
        if (text[i] == '\n') {
            lines = lines + 1;
        }
        i = i + 1;
    }
    return lines;
}

Session makeSession(const string& id, int enter, int exit, int views, int picks, int returns, int purchases) {
    Session s;
    s.id = id;
    s.enter = enter;
    s.exit = exit;
    s.views = views;
    s.picks = picks;
    s.returns = returns;
    s.purchases = purchases;
    return s;
}

// Runs the project main() with the given arguments.
// cout and cerr are captured so the report does not fill the test output.
int runMain(vector<string> args, string& out, string& err) {
    vector<char*> argv;
    int i = 0;
    while (i < (int)args.size()) {
        argv.push_back(&args[i][0]);
        i = i + 1;
    }
    ostringstream outText;
    ostringstream errText;
    streambuf* oldOut = cout.rdbuf(outText.rdbuf());
    streambuf* oldErr = cerr.rdbuf(errText.rdbuf());
    ios::fmtflags oldFlags = cout.flags();
    streamsize oldPrecision = cout.precision();

    int code = smartretail_main((int)argv.size(), argv.data());

    cout.rdbuf(oldOut);
    cerr.rdbuf(oldErr);
    cout.flags(oldFlags);
    cout.precision(oldPrecision);
    out = outText.str();
    err = errText.str();
    return code;
}

const string HEADER = "session_id,dwell_min,view,pick,return,purchase\n";
const string USAGE = "Usage: p2 <data_folder> [--export <file.csv>]\n";

int main() {
    const string file = "bin/test_t13_out.csv";
    string out;
    string err;

    // ----- exportCsv called directly -----
    vector<Session> none;
    bool ok = exportCsv(file, none);
    check("T13-01", "no sessions: header only", "true\n" + HEADER, string(ok ? "true" : "false") + "\n" + readFile(file));

    vector<Session> one;
    one.push_back(makeSession("ANON-8821", 600, 615, 3, 2, 1, 1));
    exportCsv(file, one);
    check("T13-02", "valid dwell 10:00 -> 10:15", HEADER + "ANON-8821,15,3,2,1,1\n", readFile(file));

    vector<Session> missing;
    missing.push_back(makeSession("A", -1, 615, 1, 0, 0, 0));
    missing.push_back(makeSession("B", 600, -1, 0, 1, 0, 0));
    exportCsv(file, missing);
    check("T13-03", "missing ENTER or EXIT: dwell_min empty", HEADER + "A,,1,0,0,0\nB,,0,1,0,0\n", readFile(file));

    vector<Session> backwards;
    backwards.push_back(makeSession("X1", 615, 600, 0, 0, 0, 0));
    exportCsv(file, backwards);
    check("T13-04", "EXIT before ENTER: dwell_min empty", HEADER + "X1,,0,0,0,0\n", readFile(file));

    vector<Session> zero;
    zero.push_back(makeSession("Z", 600, 600, 0, 0, 0, 0));
    exportCsv(file, zero);
    check("T13-05", "ENTER and EXIT at the same minute: 0, not empty", HEADER + "Z,0,0,0,0,0\n", readFile(file));

    ok = exportCsv("no_such_folder/out.csv", one);
    check("T13-06", "folder does not exist: returns false, nothing written", "false",
          string(ok ? "true" : "false"));

    // ----- through main() -----
    std::remove(file.c_str());
    int code = runMain({"p2", "data/sample", "--export", file}, out, err);
    string sampleCsv = HEADER +
        "ANON-8821,15,3,2,1,1\n"
        "ANON-8822,11,2,0,0,0\n"
        "ANON-8823,13,1,1,0,1\n"
        "ANON-8824,8,1,0,0,0\n";
    check("T13-07", "data/sample --export: same 4 rows as the session table", "exit=0\n" + sampleCsv,
          "exit=" + to_string(code) + "\n" + readFile(file));

    string withExport = out;
    runMain({"p2", "data/sample"}, out, err);
    check("T13-08", "report on cout is the same with and without --export", out, withExport);

    code = runMain({"p2", "data/full", "--export", file}, out, err);
    string fullCsv = readFile(file);
    string fullLines = "exit=" + to_string(code) + ", lines=" + to_string(countLines(fullCsv));
    check("T13-09", "data/full: header + 120 sessions", "exit=0, lines=121", fullLines);

    string naRows = "";
    istringstream rows(fullCsv);
    string row;
    while (getline(rows, row)) {
        if (row.find(",,") != string::npos) {
            naRows = naRows + row + "\n";
        }
    }
    check("T13-10", "data/full: only the 4 n/a sessions have an empty dwell_min",
          "ANON-9060,,4,2,1,0\nANON-9013,,3,1,0,0\nANON-9047,,2,0,0,0\nANON-9088,,5,3,1,2\n", naRows);

    code = runMain({"p2", "data/edge/dirty", "--export", file}, out, err);
    check("T13-11", "data/edge/dirty: X1 and X2 both empty dwell_min", "exit=0\n" + HEADER + "X1,,0,0,0,0\nX2,,1,0,0,0\n",
          "exit=" + to_string(code) + "\n" + readFile(file));

    code = runMain({"p2", "data/edge/empty", "--export", file}, out, err);
    check("T13-12", "data/edge/empty: header only", "exit=0\n" + HEADER, "exit=" + to_string(code) + "\n" + readFile(file));

    code = runMain({"p2", "data/sample", "--export"}, out, err);
    check("T13-13", "--export without a file name", "exit=1\n" + USAGE, "exit=" + to_string(code) + "\n" + err);

    code = runMain({"p2", "data/sample", "--csv", file}, out, err);
    check("T13-14", "unknown option", "exit=1\n" + USAGE, "exit=" + to_string(code) + "\n" + err);

    code = runMain({"p2", "data/sample", "--export", "no_such_folder/out.csv"}, out, err);
    check("T13-15", "cannot write the file: error on cerr, exit 1",
          "exit=1\nError: cannot write no_such_folder/out.csv\n", "exit=" + to_string(code) + "\n" + err);

    // ----- review of PR #28 (Kien) -----
    code = runMain({"p2", "data/sample", "--export", ""}, out, err);
    check("T13-16", "--export with an empty file name", "exit=1\n" + USAGE, "exit=" + to_string(code) + "\n" + err);

    // Only paths under bin/ are used, so a failing check can never overwrite the real data files.
    vector<string> inputNames = {"bin/products.csv", "bin\\customer_events.csv", "bin/identity_links.csv"};
    int k = 0;
    while (k < (int)inputNames.size()) {
        std::remove(inputNames[k].c_str());
        code = runMain({"p2", "data/sample", "--export", inputNames[k]}, out, err);
        check("T13-" + to_string(17 + k), "export path named like an input file: " + inputNames[k],
              "exit=1\nError: --export must not overwrite an input file: " + inputNames[k] + "\n<no file>\nno report",
              "exit=" + to_string(code) + "\n" + err + readFile(inputNames[k]) + "\n" + (out == "" ? "no report" : "report printed"));
        k = k + 1;
    }

    // ----- second review of PR #28 (Kien): other spellings of an input file -----
    // Work on a copy of data/sample in bin/, so the real data is never at risk.
    const string dir = "bin/t13_in";
    filesystem::remove_all(dir);
    filesystem::create_directories(dir);
    filesystem::copy_file("data/sample/products.csv", dir + "/products.csv");
    filesystem::copy_file("data/sample/customer_events.csv", dir + "/customer_events.csv");
    const string original = readFile(dir + "/products.csv");

    vector<string> spellings = {dir + "/PRODUCTS.CSV", dir + "/Customer_Events.Csv", dir + "/products.csv.", dir + "/products.csv "};
    k = 0;
    while (k < (int)spellings.size()) {
        code = runMain({"p2", dir, "--export", spellings[k]}, out, err);
        check("T13-" + to_string(20 + k), "export path \"" + spellings[k] + "\"",
              "exit=1\nError: --export must not overwrite an input file: " + spellings[k] + "\ninput unchanged",
              "exit=" + to_string(code) + "\n" + err + (readFile(dir + "/products.csv") == original ? "input unchanged" : "INPUT CHANGED"));
        k = k + 1;
    }

    // A second name (hard link) for the same products.csv: blocked by filesystem::equivalent.
    filesystem::create_hard_link(dir + "/products.csv", dir + "/other.csv");
    code = runMain({"p2", dir, "--export", dir + "/other.csv"}, out, err);
    check("T13-24", "export path is another name (hard link) of products.csv",
          "exit=1\nError: --export must not overwrite an input file: " + dir + "/other.csv\ninput unchanged",
          "exit=" + to_string(code) + "\n" + err + (readFile(dir + "/products.csv") == original ? "input unchanged" : "INPUT CHANGED"));

    code = runMain({"p2", dir, "--export", dir + "/report.csv"}, out, err);
    check("T13-25", "normal file in the same folder is still allowed", "exit=0\n" + sampleCsv,
          "exit=" + to_string(code) + "\n" + readFile(dir + "/report.csv"));
    filesystem::remove_all(dir);

    std::remove(file.c_str());
    cout << "Result: " << passed << "/" << total << " tests passed" << '\n';
    if (passed != total) {
        return 1;
    }
    return 0;
}
