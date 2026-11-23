// Practical 12: Mini project - Library Management System (console application).
// Combines OOP (encapsulation, inheritance, polymorphism), STL (map, vector), custom exceptions,
// CSV file I/O and input validation.
//
//   ./library            interactive menu
//   ./library --demo     scripted demonstration with normal and error cases
//   ./library --selftest automatic checks of the core logic
#include <algorithm>
#include <cassert>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

// ---------- exceptions ----------
class LibraryError : public exception {
    string msg_;
public:
    explicit LibraryError(string m) : msg_(move(m)) {}
    const char* what() const noexcept override { return msg_.c_str(); }
};
struct BookNotFound : LibraryError { explicit BookNotFound(int id) : LibraryError("no book with id " + to_string(id)) {} };
struct BookUnavailable : LibraryError { explicit BookUnavailable(const string& t) : LibraryError("'" + t + "' is already issued") {} };
struct NotIssued : LibraryError { explicit NotIssued(const string& t) : LibraryError("'" + t + "' was not issued") {} };
struct InvalidInput : LibraryError { explicit InvalidInput(const string& m) : LibraryError("invalid input: " + m) {} };
struct FileError : LibraryError { explicit FileError(const string& m) : LibraryError("file error: " + m) {} };

// ---------- classes ----------
class Item {                                      // abstract base: anything the library can lend
protected:
    int id_;
    string title_;
public:
    Item(int id, string title) : id_(id), title_(move(title)) {}
    virtual ~Item() = default;
    int id() const { return id_; }
    const string& title() const { return title_; }
    virtual string describe() const = 0;          // runtime polymorphism
};

class Book : public Item {
    string author_;
    bool available_;
public:
    Book(int id, string title, string author, bool available = true)
        : Item(id, move(title)), author_(move(author)), available_(available) {}
    const string& author() const { return author_; }
    bool available() const { return available_; }
    void issue() { if (!available_) throw BookUnavailable(title_); available_ = false; }
    void giveBack() { if (available_) throw NotIssued(title_); available_ = true; }
    string describe() const override {
        ostringstream os;
        os << left << setw(4) << id_ << setw(40) << title_ << setw(22) << author_ << (available_ ? "available" : "issued");
        return os.str();
    }
};

// ---------- CSV helpers (fields containing commas or quotes are quoted) ----------
string csvEscape(const string& s) {
    if (s.find_first_of(",\"\n") == string::npos) return s;
    string out = "\"";
    for (char c : s) { if (c == '"') out += '"'; out += c; }
    return out + "\"";
}
vector<string> csvSplit(const string& line) {
    vector<string> fields; string cur; bool quoted = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (quoted) {
            if (c == '"' && i + 1 < line.size() && line[i + 1] == '"') { cur += '"'; ++i; }
            else if (c == '"') quoted = false;
            else cur += c;
        } else if (c == '"') quoted = true;
        else if (c == ',') { fields.push_back(cur); cur.clear(); }
        else cur += c;
    }
    fields.push_back(cur);
    return fields;
}

class Library {
    map<int, Book> books_;                        // STL map: fast lookup by book id
    int nextId_ = 1;
public:
    int add(const string& title, const string& author) {
        if (title.empty() || author.empty()) throw InvalidInput("title and author must not be empty");
        int id = nextId_++;
        books_.emplace(id, Book(id, title, author));
        return id;
    }
    Book& find(int id) {
        auto it = books_.find(id);
        if (it == books_.end()) throw BookNotFound(id);
        return it->second;
    }
    vector<const Book*> search(const string& text) const {
        auto lower = [](string s) { transform(s.begin(), s.end(), s.begin(), ::tolower); return s; };
        vector<const Book*> found; string t = lower(text);
        for (const auto& [id, b] : books_)
            if (lower(b.title()).find(t) != string::npos || lower(b.author()).find(t) != string::npos) found.push_back(&b);
        return found;
    }
    void issue(int id) { find(id).issue(); }
    void giveBack(int id) { find(id).giveBack(); }
    size_t size() const { return books_.size(); }
    void listAll(ostream& os) const {
        if (books_.empty()) { os << "(no books)\n"; return; }
        for (const auto& [id, b] : books_) os << b.describe() << '\n';
    }
    void save(const string& path) const {
        ofstream out(path);
        if (!out) throw FileError("cannot write " + path);
        out << "id,title,author,available\n";
        for (const auto& [id, b] : books_) out << id << ',' << csvEscape(b.title()) << ',' << csvEscape(b.author()) << ',' << (b.available() ? 1 : 0) << '\n';
        if (!out) throw FileError("write failed for " + path);
    }
    int load(const string& path) {                // returns number of skipped bad lines
        ifstream in(path);
        if (!in) throw FileError("cannot open " + path);
        books_.clear(); nextId_ = 1;
        string line; getline(in, line);           // header
        int skipped = 0;
        while (getline(in, line)) {
            auto f = csvSplit(line);
            try {
                if (f.size() != 4) throw InvalidInput("wrong number of fields");
                int id = stoi(f[0]);
                if (id <= 0 || f[1].empty() || (f[3] != "0" && f[3] != "1")) throw InvalidInput("bad values");
                books_.emplace(id, Book(id, f[1], f[2], f[3] == "1"));
                nextId_ = max(nextId_, id + 1);
            } catch (const exception&) { ++skipped; }
        }
        return skipped;
    }
};

// ---------- console helpers ----------
int readInt(istream& in, const string& prompt) {
    cout << prompt; string s; getline(in, s);
    try { size_t used; int v = stoi(s, &used); if (used != s.size()) throw 0; return v; }
    catch (...) { throw InvalidInput("'" + s + "' is not a whole number"); }
}
string readLine(istream& in, const string& prompt) { cout << prompt; string s; getline(in, s); return s; }

void showSearch(const Library& lib, const string& text) {
    auto r = lib.search(text);
    cout << "search '" << text << "': " << r.size() << " result(s)\n";
    for (auto* b : r) cout << "  " << b->describe() << '\n';
}

void demo(const string& path) {
    cout << "=== DEMO: normal cases ===\n";
    Library lib;
    lib.add("The C++ Programming Language", "Bjarne Stroustrup");
    lib.add("Clean Code", "Robert C. Martin");
    lib.add("Effective Modern C++, 2nd printing", "Scott Meyers");   // comma in title tests CSV quoting
    lib.listAll(cout);
    showSearch(lib, "c++");
    lib.issue(2);  cout << "issued book 2\n";
    lib.listAll(cout);
    lib.giveBack(2); cout << "returned book 2\n";
    lib.issue(1);
    lib.save(path); cout << "saved " << lib.size() << " books to " << path << '\n';

    cout << "\n=== DEMO: reload from file ===\n";
    Library again;
    int skipped = again.load(path);
    cout << "loaded " << again.size() << " books, " << skipped << " bad line(s) skipped\n";
    again.listAll(cout);

    cout << "\n=== DEMO: error cases ===\n";
    auto attempt = [&](const string& what, auto action) {
        try { action(); cout << what << ": ok\n"; }
        catch (const LibraryError& e) { cout << what << ": ERROR -> " << e.what() << '\n'; }
    };
    attempt("issue book 1 again", [&] { again.issue(1); });
    attempt("return book 2 (not issued)", [&] { again.giveBack(2); });
    attempt("issue unknown book 99", [&] { again.issue(99); });
    attempt("add book with empty title", [&] { again.add("", "Someone"); });
    attempt("load missing file", [&] { Library x; x.load("does_not_exist.csv"); });
}

void selfTest() {
    Library lib;
    int a = lib.add("A", "X"), b = lib.add("B, with comma", "Y\"Z");
    assert(lib.size() == 2);
    lib.issue(a);
    bool threw = false; try { lib.issue(a); } catch (const BookUnavailable&) { threw = true; } assert(threw);
    threw = false; try { lib.giveBack(b); } catch (const NotIssued&) { threw = true; } assert(threw);
    threw = false; try { lib.find(42); } catch (const BookNotFound&) { threw = true; } assert(threw);
    lib.save("selftest.csv");
    Library copy; assert(copy.load("selftest.csv") == 0 && copy.size() == 2);
    assert(copy.find(b).title() == "B, with comma" && copy.find(b).author() == "Y\"Z");
    assert(!copy.find(a).available() && copy.find(b).available());
    assert(csvSplit("1,\"a,b\",c,0").size() == 4);
    cout << "selftest: all checks passed\n";
}

void menu(const string& path) {
    Library lib;
    try { int s = lib.load(path); cout << "Loaded " << lib.size() << " books from " << path << " (" << s << " skipped)\n"; }
    catch (const FileError&) { cout << "No saved data yet; starting empty.\n"; }
    for (;;) {
        cout << "\n1 Add  2 List  3 Search  4 Issue  5 Return  6 Save  0 Exit\n";
        try {
            int choice = readInt(cin, "Choice: ");
            if (choice == 0) { lib.save(path); cout << "Saved. Goodbye.\n"; return; }
            if (choice == 1) { string t = readLine(cin, "Title: "), a = readLine(cin, "Author: "); cout << "Added with id " << lib.add(t, a) << '\n'; }
            else if (choice == 2) lib.listAll(cout);
            else if (choice == 3) showSearch(lib, readLine(cin, "Search text: "));
            else if (choice == 4) { lib.issue(readInt(cin, "Book id: ")); cout << "Issued.\n"; }
            else if (choice == 5) { lib.giveBack(readInt(cin, "Book id: ")); cout << "Returned.\n"; }
            else if (choice == 6) { lib.save(path); cout << "Saved.\n"; }
            else throw InvalidInput("choose 0 to 6");
        } catch (const LibraryError& e) { cout << "Error: " << e.what() << '\n'; }
        if (!cin) return;                          // end of input
    }
}

int main(int argc, char** argv) {
    string mode = argc > 1 ? argv[1] : "";
    try {
        if (mode == "--demo") demo("books_demo.csv");
        else if (mode == "--selftest") selfTest();
        else menu("books.csv");
    } catch (const LibraryError& e) { cerr << "fatal: " << e.what() << '\n'; return 1; }
    return 0;
}
