// Practical 11: CSV student records with fstream, plus seekg/tellg/seekp/tellp demonstrations.
// CSV format (one record per line, header first):  id,name,marks
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct Student {
    int id;
    string name;
    double marks;
};

bool writeCsv(const string& path, const vector<Student>& students) {
    ofstream out(path);
    if (!out) { cerr << "cannot open " << path << " for writing\n"; return false; }
    out << "id,name,marks\n";
    for (const auto& s : students) out << s.id << ',' << s.name << ',' << s.marks << '\n';
    out.flush();
    return static_cast<bool>(out);                   // false if any write failed
}

vector<Student> readCsv(const string& path) {
    vector<Student> result;
    ifstream in(path);
    if (!in) { cerr << "cannot open " << path << " for reading\n"; return result; }
    string line;
    getline(in, line);                               // skip the header
    int lineNo = 1;
    while (getline(in, line)) {
        ++lineNo;
        stringstream ss(line);
        string id, name, marks;
        if (!getline(ss, id, ',') || !getline(ss, name, ',') || !getline(ss, marks)) {
            cerr << "line " << lineNo << ": malformed, skipped (" << line << ")\n"; continue;
        }
        try { result.push_back({stoi(id), name, stod(marks)}); }
        catch (const exception&) { cerr << "line " << lineNo << ": bad number, skipped (" << line << ")\n"; }
    }
    return result;
}

void printStudents(const vector<Student>& v) {
    cout << left << setw(6) << "ID" << setw(12) << "Name" << "Marks\n";
    for (const auto& s : v) cout << left << setw(6) << s.id << setw(12) << s.name << s.marks << '\n';
}

// File-position demo on a separate plain text file, so the CSV code stays simple.
void positionDemo() {
    cout << "\n--- seekg / tellg (GET position: used for reading) ---\n";
    { ofstream f("position_demo.txt"); f << "ABCDEFGHIJ"; }
    ifstream in("position_demo.txt");
    cout << "tellg at start: " << in.tellg() << '\n';
    char c; in >> c;
    cout << "read '" << c << "', tellg now: " << in.tellg() << '\n';
    in.seekg(5);                                      // jump to byte 5
    in >> c;
    cout << "after seekg(5) read '" << c << "', tellg: " << in.tellg() << '\n';
    in.seekg(-2, ios::end);                           // 2 bytes before the end
    in >> c;
    cout << "after seekg(-2, end) read '" << c << "'\n";
    in.close();

    cout << "\n--- seekp / tellp (PUT position: used for writing) ---\n";
    fstream f("position_demo.txt", ios::in | ios::out);
    cout << "tellp at start: " << f.tellp() << '\n';
    f.seekp(3);
    f << "xyz";                                       // overwrite bytes 3..5
    cout << "after writing 'xyz' at seekp(3), tellp: " << f.tellp() << '\n';
    f.seekg(0);
    string content; f >> content;
    cout << "file now contains: " << content << "\n";
    cout << "(a stream has two positions: the get position and the put position)\n";
}

int main() {
    vector<Student> students = {{101, "Asha", 88.5}, {102, "Ravi", 72}, {103, "Meera", 91.25}};
    if (!writeCsv("students.csv", students)) return 1;
    cout << "Wrote " << students.size() << " records to students.csv\n";

    // Add a malformed line to show that bad input is handled, not trusted.
    { ofstream bad("students.csv", ios::app); bad << "104,Broken\n105,Neha,abc\n"; }

    vector<Student> back = readCsv("students.csv");
    cout << "\nRead back " << back.size() << " valid records:\n";
    printStudents(back);
    positionDemo();
    return 0;
}
