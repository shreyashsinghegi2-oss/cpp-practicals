// Practical 12: Mini project - Personal Finance Manager (console application).
// Tracks income and expenses, sets category budgets, reports savings, and calculates loan EMI and SIP growth.
// Combines OOP (encapsulation, inheritance, polymorphism), STL (vector, map), custom exceptions,
// CSV file I/O and input validation.
//
//   ./app            interactive menu
//   ./app --demo     scripted demonstration with normal and error cases
//   ./app --selftest automatic checks of the core logic
//
// Money is stored as an integer number of paise (1 rupee = 100 paise) so that adding amounts never
// produces floating-point rounding errors.
#include <algorithm>
#include <cassert>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

using Paise = long long;

// ---------- exceptions ----------
class FinanceError : public exception {
    string msg_;
public:
    explicit FinanceError(string m) : msg_(move(m)) {}
    const char* what() const noexcept override { return msg_.c_str(); }
};
struct InvalidAmount : FinanceError { explicit InvalidAmount(const string& s) : FinanceError("invalid amount: '" + s + "'") {} };
struct InvalidDate : FinanceError { explicit InvalidDate(const string& s) : FinanceError("invalid date (use YYYY-MM-DD): '" + s + "'") {} };
struct InvalidInput : FinanceError { explicit InvalidInput(const string& m) : FinanceError("invalid input: " + m) {} };
struct FileError : FinanceError { explicit FileError(const string& m) : FinanceError("file error: " + m) {} };

// ---------- money helpers ----------
// "1234.5" -> 123450 paise. Rejects negatives, letters and more than two decimal places.
Paise parseMoney(const string& text) {
    if (text.empty()) throw InvalidAmount(text);
    size_t dot = text.find('.');
    string whole = text.substr(0, dot), frac = dot == string::npos ? "" : text.substr(dot + 1);
    auto digits = [](const string& s) { return all_of(s.begin(), s.end(), ::isdigit); };
    if (whole.empty() || !digits(whole) || !digits(frac) || frac.size() > 2 || whole.size() > 12) throw InvalidAmount(text);
    while (frac.size() < 2) frac += '0';
    Paise v = stoll(whole) * 100 + (frac.empty() ? 0 : stoll(frac));
    if (v <= 0) throw InvalidAmount(text);
    return v;
}
// Indian digit grouping: 1234567.5 -> "Rs 12,34,567.50"
string formatMoney(Paise p) {
    bool neg = p < 0; if (neg) p = -p;
    string whole = to_string(p / 100), out;
    size_t n = whole.size();
    if (n <= 3) out = whole;
    else {
        out = whole.substr(n - 3);
        string rest = whole.substr(0, n - 3);
        while (rest.size() > 2) { out = rest.substr(rest.size() - 2) + "," + out; rest.erase(rest.size() - 2); }
        out = rest + "," + out;
    }
    ostringstream os; os << (neg ? "-" : "") << "Rs " << out << '.' << setw(2) << setfill('0') << p % 100;
    return os.str();
}
bool validDate(const string& d) {
    if (d.size() != 10 || d[4] != '-' || d[7] != '-') return false;
    for (size_t i : {0, 1, 2, 3, 5, 6, 8, 9}) if (!isdigit(d[i])) return false;
    int m = stoi(d.substr(5, 2)), day = stoi(d.substr(8, 2));
    return m >= 1 && m <= 12 && day >= 1 && day <= 31;
}

// ---------- financial formulas (the same formulas used in the ArthaMind project) ----------
// EMI = P * r * (1+r)^n / ((1+r)^n - 1), r = annual rate / 12 / 100, n = months
double emi(double principal, double annualRatePercent, int months) {
    if (principal <= 0 || months <= 0 || annualRatePercent < 0) throw InvalidInput("principal, months must be positive and rate not negative");
    double r = annualRatePercent / 12 / 100;
    if (r == 0) return principal / months;
    double g = pow(1 + r, months);
    return principal * r * g / (g - 1);
}
// SIP future value (instalment at the start of each month) = P * ((1+r)^n - 1) / r * (1+r)
double sipFutureValue(double monthly, double annualRatePercent, int months) {
    if (monthly <= 0 || months <= 0 || annualRatePercent < 0) throw InvalidInput("monthly amount, months must be positive and rate not negative");
    double r = annualRatePercent / 12 / 100;
    if (r == 0) return monthly * months;
    return monthly * (pow(1 + r, months) - 1) / r * (1 + r);
}

// ---------- classes ----------
class Transaction {                                 // abstract base class
protected:
    int id_;
    string date_, category_, note_;
    Paise amount_;                                  // always positive; the type decides the direction
public:
    Transaction(int id, string date, string category, Paise amount, string note)
        : id_(id), date_(move(date)), category_(move(category)), note_(move(note)), amount_(amount) {}
    virtual ~Transaction() = default;
    int id() const { return id_; }
    const string& date() const { return date_; }
    const string& category() const { return category_; }
    const string& note() const { return note_; }
    Paise amount() const { return amount_; }
    virtual string type() const = 0;
    virtual Paise signedAmount() const = 0;         // runtime polymorphism: +amount or -amount
};
class Income : public Transaction {
public:
    using Transaction::Transaction;
    string type() const override { return "income"; }
    Paise signedAmount() const override { return amount_; }
};
class Expense : public Transaction {
public:
    using Transaction::Transaction;
    string type() const override { return "expense"; }
    Paise signedAmount() const override { return -amount_; }
};

string csvEscape(const string& s) {
    if (s.find_first_of(",\"\n") == string::npos) return s;
    string out = "\"";
    for (char c : s) { if (c == '"') out += '"'; out += c; }
    return out + "\"";
}
vector<string> csvSplit(const string& line) {
    vector<string> f; string cur; bool q = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (q) { if (c == '"' && i + 1 < line.size() && line[i + 1] == '"') { cur += '"'; ++i; } else if (c == '"') q = false; else cur += c; }
        else if (c == '"') q = true;
        else if (c == ',') { f.push_back(cur); cur.clear(); }
        else cur += c;
    }
    f.push_back(cur);
    return f;
}

class FinanceManager {
    vector<unique_ptr<Transaction>> items_;         // STL vector of polymorphic objects
    map<string, Paise> budgets_;                    // category -> monthly budget
    int nextId_ = 1;
public:
    int add(const string& type, const string& date, const string& category, const string& amountText, const string& note = "") {
        if (type != "income" && type != "expense") throw InvalidInput("type must be income or expense");
        if (!validDate(date)) throw InvalidDate(date);
        if (category.empty()) throw InvalidInput("category must not be empty");
        Paise amt = parseMoney(amountText);
        int id = nextId_++;
        if (type == "income") items_.push_back(make_unique<Income>(id, date, category, amt, note));
        else items_.push_back(make_unique<Expense>(id, date, category, amt, note));
        return id;
    }
    void setBudget(const string& category, const string& amountText) { budgets_[category] = parseMoney(amountText); }
    size_t size() const { return items_.size(); }
    Paise totalIncome() const { Paise t = 0; for (auto& x : items_) if (x->signedAmount() > 0) t += x->amount(); return t; }
    Paise totalExpense() const { Paise t = 0; for (auto& x : items_) if (x->signedAmount() < 0) t += x->amount(); return t; }
    Paise savings() const { Paise t = 0; for (auto& x : items_) t += x->signedAmount(); return t; }
    double savingsRatePercent() const { Paise inc = totalIncome(); return inc == 0 ? 0.0 : 100.0 * savings() / inc; }
    map<string, Paise> expenseByCategory() const {
        map<string, Paise> m;
        for (auto& x : items_) if (x->signedAmount() < 0) m[x->category()] += x->amount();
        return m;
    }
    void list(ostream& os) const {
        if (items_.empty()) { os << "(no transactions)\n"; return; }
        for (auto& x : items_)
            os << left << setw(4) << x->id() << setw(12) << x->date() << setw(9) << x->type() << setw(14) << x->category()
               << right << setw(16) << formatMoney(x->amount()) << "  " << left << x->note() << '\n';
    }
    void report(ostream& os) const {
        os << "Income:  " << formatMoney(totalIncome()) << '\n' << "Expense: " << formatMoney(totalExpense()) << '\n'
           << "Savings: " << formatMoney(savings()) << "  (savings rate " << fixed << setprecision(1) << savingsRatePercent() << "%)\n";
        auto byCat = expenseByCategory();
        vector<pair<string, Paise>> rows(byCat.begin(), byCat.end());
        sort(rows.begin(), rows.end(), [](auto& a, auto& b) { return a.second > b.second; });
        os << "Spending by category (highest first):\n";
        for (auto& [cat, amt] : rows) {
            os << "  " << left << setw(14) << cat << right << setw(16) << formatMoney(amt);
            auto b = budgets_.find(cat);
            if (b != budgets_.end()) os << "   budget " << formatMoney(b->second) << (amt > b->second ? "   OVER BUDGET by " + formatMoney(amt - b->second) : "   within budget");
            os << '\n';
        }
    }
    void save(const string& path) const {
        ofstream out(path);
        if (!out) throw FileError("cannot write " + path);
        out << "id,date,type,category,amount_paise,note\n";
        for (auto& x : items_) out << x->id() << ',' << x->date() << ',' << x->type() << ',' << csvEscape(x->category()) << ',' << x->amount() << ',' << csvEscape(x->note()) << '\n';
        if (!out) throw FileError("write failed for " + path);
    }
    int load(const string& path) {                  // returns the number of bad lines skipped
        ifstream in(path);
        if (!in) throw FileError("cannot open " + path);
        items_.clear(); nextId_ = 1;
        string line; getline(in, line);
        int skipped = 0;
        while (getline(in, line)) {
            auto f = csvSplit(line);
            try {
                if (f.size() != 6) throw InvalidInput("wrong number of fields");
                int id = stoi(f[0]); Paise amt = stoll(f[4]);
                if (id <= 0 || amt <= 0 || !validDate(f[1]) || f[3].empty() || (f[2] != "income" && f[2] != "expense")) throw InvalidInput("bad values");
                if (f[2] == "income") items_.push_back(make_unique<Income>(id, f[1], f[3], amt, f[5]));
                else items_.push_back(make_unique<Expense>(id, f[1], f[3], amt, f[5]));
                nextId_ = max(nextId_, id + 1);
            } catch (const exception&) { ++skipped; }
        }
        return skipped;
    }
};

// ---------- console ----------
string readLine(const string& prompt) { cout << prompt; string s; getline(cin, s); return s; }
void printMoneyLine(const string& label, double rupees) { cout << label << formatMoney(llround(rupees * 100)) << '\n'; }

void demo(const string& path) {
    cout << "=== DEMO: normal cases ===\n";
    FinanceManager fm;
    fm.add("income", "2026-11-01", "Salary", "50000", "November salary");
    fm.add("income", "2026-11-10", "Freelance", "12500.50", "website project");
    fm.add("expense", "2026-11-02", "Rent", "15000");
    fm.add("expense", "2026-11-05", "Food", "6200.75", "groceries, dining");   // comma in the note tests CSV quoting
    fm.add("expense", "2026-11-12", "Travel", "2300");
    fm.add("expense", "2026-11-20", "Food", "3100.25");
    fm.setBudget("Food", "8000"); fm.setBudget("Rent", "15000"); fm.setBudget("Travel", "2000");
    fm.list(cout);
    cout << '\n'; fm.report(cout);

    cout << "\n=== DEMO: calculators ===\n";
    printMoneyLine("EMI for Rs 10,00,000 at 8.5% for 240 months: ", emi(1000000, 8.5, 240));
    printMoneyLine("SIP of Rs 10,000/month at 12% for 15 years (180 months) grows to: ", sipFutureValue(10000, 12, 180));
    printMoneyLine("Total invested in that SIP: ", 10000.0 * 180);

    fm.save(path); cout << "\nsaved " << fm.size() << " transactions to " << path << '\n';
    FinanceManager again; int skipped = again.load(path);
    cout << "reloaded " << again.size() << " transactions, " << skipped << " bad line(s) skipped; savings " << formatMoney(again.savings()) << '\n';

    cout << "\n=== DEMO: error cases ===\n";
    auto attempt = [&](const string& what, auto action) {
        try { action(); cout << what << ": ok\n"; }
        catch (const FinanceError& e) { cout << what << ": ERROR -> " << e.what() << '\n'; }
    };
    attempt("negative amount", [&] { again.add("expense", "2026-11-21", "Food", "-50"); });
    attempt("amount with letters", [&] { again.add("expense", "2026-11-21", "Food", "12abc"); });
    attempt("three decimal places", [&] { again.add("expense", "2026-11-21", "Food", "10.555"); });
    attempt("bad date", [&] { again.add("expense", "21-11-2026", "Food", "100"); });
    attempt("unknown type", [&] { again.add("gift", "2026-11-21", "Food", "100"); });
    attempt("EMI with zero months", [&] { emi(100000, 8, 0); });
    attempt("load a missing file", [&] { FinanceManager x; x.load("no_such_file.csv"); });
}

void selfTest() {
    assert(parseMoney("1234.5") == 123450 && parseMoney("0.07") == 7 && parseMoney("5") == 500);
    for (string bad : {"", "-1", "abc", "1.234", "0", "1e5", "."}) { bool threw = false; try { parseMoney(bad); } catch (const InvalidAmount&) { threw = true; } assert(threw); }
    assert(formatMoney(123456750) == "Rs 12,34,567.50" && formatMoney(99900) == "Rs 999.00" && formatMoney(100000) == "Rs 1,000.00" && formatMoney(-5) == "-Rs 0.05");
    assert(fabs(emi(1000000, 8.5, 240) - 8678.23) < 0.01);                       // matches the standard EMI result
    double fv = 0; for (int i = 0; i < 180; ++i) fv = (fv + 10000) * (1 + 0.12 / 12);   // month-by-month check of the SIP formula
    assert(fabs(sipFutureValue(10000, 12, 180) - fv) < 0.01);
    assert(fabs(emi(120000, 0, 12) - 10000) < 1e-9);
    FinanceManager fm;
    fm.add("income", "2026-01-01", "Salary", "1000"); fm.add("expense", "2026-01-02", "Food", "250.25");
    assert(fm.totalIncome() == 100000 && fm.totalExpense() == 25025 && fm.savings() == 74975);
    assert(fabs(fm.savingsRatePercent() - 74.975) < 1e-9);
    bool threw = false; try { fm.add("expense", "2026-13-40", "Food", "5"); } catch (const InvalidDate&) { threw = true; } assert(threw);
    fm.add("expense", "2026-01-03", "Fun, games", "10", "say \"hi\", ok"); fm.save("selftest.csv");
    FinanceManager copy; assert(copy.load("selftest.csv") == 0 && copy.size() == 3 && copy.savings() == fm.savings());
    cout << "selftest: all checks passed\n";
}

void menu(const string& path) {
    FinanceManager fm;
    try { int s = fm.load(path); cout << "Loaded " << fm.size() << " transactions from " << path << " (" << s << " skipped)\n"; }
    catch (const FileError&) { cout << "No saved data yet; starting empty.\n"; }
    for (;;) {
        cout << "\n1 Add income  2 Add expense  3 List  4 Report  5 Set budget  6 EMI  7 SIP  8 Save  0 Exit\n";
        string c = readLine("Choice: ");
        if (!cin) return;
        try {
            if (c == "0") { fm.save(path); cout << "Saved. Goodbye.\n"; return; }
            else if (c == "1" || c == "2") {
                string date = readLine("Date (YYYY-MM-DD): "), cat = readLine("Category: "), amt = readLine("Amount in rupees: "), note = readLine("Note (optional): ");
                cout << "Added with id " << fm.add(c == "1" ? "income" : "expense", date, cat, amt, note) << '\n';
            }
            else if (c == "3") fm.list(cout);
            else if (c == "4") fm.report(cout);
            else if (c == "5") { string cat = readLine("Category: "); fm.setBudget(cat, readLine("Monthly budget: ")); cout << "Budget set.\n"; }
            else if (c == "6") { double p = stod(readLine("Loan amount: ")), r = stod(readLine("Annual rate %: ")); int n = stoi(readLine("Months: ")); printMoneyLine("EMI: ", emi(p, r, n)); }
            else if (c == "7") { double p = stod(readLine("Monthly amount: ")), r = stod(readLine("Annual return %: ")); int n = stoi(readLine("Months: ")); printMoneyLine("Future value: ", sipFutureValue(p, r, n)); }
            else if (c == "8") { fm.save(path); cout << "Saved.\n"; }
            else throw InvalidInput("choose 0 to 8");
        } catch (const FinanceError& e) { cout << "Error: " << e.what() << '\n'; }
        catch (const exception&) { cout << "Error: please enter numbers where numbers are needed\n"; }
    }
}

int main(int argc, char** argv) {
    string mode = argc > 1 ? argv[1] : "";
    try {
        if (mode == "--demo") demo("finance_demo.csv");
        else if (mode == "--selftest") selfTest();
        else menu("finance.csv");
    } catch (const FinanceError& e) { cerr << "fatal: " << e.what() << '\n'; return 1; }
    return 0;
}
