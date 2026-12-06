#define main smartRetailMain
#include "src/main.cpp"
#undef main
#include <algorithm>
#include <stdexcept>

void require(bool ok, const string& label) {
    if (!ok) throw runtime_error(label);
}

void testFunctions() {
    vector<Interest> rows;
    addInterest(rows, "-", "ENTER");
    addInterest(rows, "-", "EXIT");
    addInterest(rows, "P001", "SCAN");
    require(rows.empty(), "ignored events");
    addInterest(rows, "P001", "RETURN");
    require(rows.size() == 1 && rows[0].score == -1, "negative score");
    addInterest(rows, "P002", "VIEW");
    addInterest(rows, "P001", "PICK");
    addInterest(rows, "P001", "PURCHASE");
    addInterest(rows, "P001", "VIEW");
    require(findOrCreateInterest(rows, "P001") == 0 && rows.size() == 2, "reuse index");
    const Interest& a = rows[0];
    require(a.views == 1 && a.picks == 1 && a.returns == 1 && a.purchases == 1
            && a.score == 8 && rows[1].score == 1, "counters and scores");
    cout << "PASS direct function checks\n";
}

void testFolder(const string& folder) {
    vector<Product> products;
    vector<Session> sessions;
    vector<Interest> rows;
    require(loadProducts(folder + "/products.csv", products), folder);
    sortProducts(products);
    require(loadEvents(folder + "/customer_events.csv", products, sessions, rows), folder);
    size_t expectedRows = 0;
    for (const Product& product : products) {
        int v = 0, p = 0, r = 0, b = 0;
        for (const Session& s : sessions) {
            v += count(s.viewed.begin(), s.viewed.end(), product.id);
            p += count(s.picked.begin(), s.picked.end(), product.id);
            r += count(s.returned.begin(), s.returned.end(), product.id);
            b += count(s.bought.begin(), s.bought.end(), product.id);
        }
        if (v + p + r + b == 0) continue;
        ++expectedRows;
        auto it = find_if(rows.begin(), rows.end(), [&](const Interest& item) {
            return item.productId == product.id;
        });
        require(it != rows.end(), folder + " missing " + product.id);
        require(it->views == v && it->picks == p && it->returns == r && it->purchases == b
                && it->score == v + 3*p - r + 5*b, folder + " wrong totals for " + product.id);
    }
    require(rows.size() == expectedRows, folder + " extra rows");
    cout << "PASS " << folder << " products=" << rows.size() << '\n';
    if (folder == "data/sample")
        for (const Interest& item : rows) cout << item.productId << "=" << item.score << " ";
    if (folder == "data/sample") cout << '\n';
}

int main() {
    try {
        testFunctions();
        for (const char* folder : {"data/sample", "data/full", "data/edge/empty", "data/edge/dirty"})
            testFolder(folder);
    } catch (const exception& error) {
        cerr << "FAIL " << error.what() << '\n';
        return 1;
    }
    return 0;
}
