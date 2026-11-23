// Practical 05: single and multilevel inheritance: Person -> Student -> GraduateStudent.
#include <iostream>
#include <string>
using namespace std;

class Person {                                   // base class
protected:
    string name;
    int age;
public:
    Person(const string& n, int a) : name(n), age(a) {}
    void display() const { cout << "Name: " << name << ", Age: " << age << '\n'; }
};

class Student : public Person {                  // single inheritance: Person -> Student
protected:
    int studentId;
    string course;
public:
    Student(const string& n, int a, int id, const string& c) : Person(n, a), studentId(id), course(c) {}
    void display() const {
        Person::display();                       // reuse the base class behaviour
        cout << "Student ID: " << studentId << ", Course: " << course << '\n';
    }
};

class GraduateStudent : public Student {         // multilevel inheritance: Person -> Student -> GraduateStudent
    string researchTopic;
    string supervisor;
public:
    GraduateStudent(const string& n, int a, int id, const string& c, const string& topic, const string& sup)
        : Student(n, a, id, c), researchTopic(topic), supervisor(sup) {}
    void display() const {
        Student::display();
        cout << "Research: " << researchTopic << ", Supervisor: " << supervisor
             << " (inherited name used here: " << name << ")\n";   // protected member is accessible
    }
};

int main() {
    cout << "--- Student (single inheritance) ---\n";
    Student s("Meera", 19, 2101, "B.Tech CSE");
    s.display();
    cout << "\n--- GraduateStudent (multilevel inheritance) ---\n";
    GraduateStudent g("Arjun", 24, 9005, "M.Tech CSE", "Verified financial calculators", "Prof. Rao");
    g.display();
    return 0;
}
