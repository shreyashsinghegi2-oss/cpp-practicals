// Practical 01: C++ fundamentals - data types, constants, variables, operators, input/output.
#include <iostream>
#include <string>
using namespace std;

int main() {
    const int PASS_MARK = 40;              // const value: it can never change after initialisation
    const double MAX_MARKS = 100.0;

    string name;                           // variables of different types
    int age = 0;
    double marks = 0.0;
    char grade = 'F';
    bool passed = false;

    cout << "Enter your name: ";
    getline(cin, name);
    cout << "Enter your age: ";
    cin >> age;
    cout << "Enter your marks out of " << MAX_MARKS << ": ";
    cin >> marks;

    // Arithmetic operators
    double percentage = (marks / MAX_MARKS) * 100;
    int ageInFiveYears = age + 5;
    int remainder = age % 2;

    // Relational and logical operators
    passed = (marks >= PASS_MARK) && (marks <= MAX_MARKS);
    if (marks >= 75) grade = 'A';
    else if (marks >= 60) grade = 'B';
    else if (marks >= PASS_MARK) grade = 'C';

    cout << "\n--- Result ---\n";
    cout << "Name: " << name << '\n';
    cout << "Age: " << age << " (in five years: " << ageInFiveYears << ", age % 2 = " << remainder << ")\n";
    cout << "Marks: " << marks << " -> " << percentage << "%\n";
    cout << "Grade: " << grade << '\n';
    cout << "Passed: " << (passed ? "yes" : "no") << '\n';
    cout << "sizeof(int)=" << sizeof(int) << " sizeof(double)=" << sizeof(double)
         << " sizeof(char)=" << sizeof(char) << " sizeof(bool)=" << sizeof(bool) << '\n';
    return 0;
}
