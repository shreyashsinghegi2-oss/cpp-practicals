// Practical 04: RAII and smart pointers (unique_ptr and shared_ptr) compared with raw pointers.
#include <iostream>
#include <memory>
#include <string>
using namespace std;

struct Resource {
    string name;
    explicit Resource(string n) : name(move(n)) { cout << "  acquire " << name << '\n'; }
    ~Resource() { cout << "  release " << name << '\n'; }
};

void rawPointerVersion() {
    cout << "[raw] manual new/delete\n";
    Resource* r = new Resource("raw-resource");
    // If an exception or an early return happened here, delete would be skipped (a leak).
    delete r;                                  // we must remember to do this ourselves
}

void uniquePtrVersion() {
    cout << "[unique_ptr] one owner, released automatically at end of scope\n";
    unique_ptr<Resource> r = make_unique<Resource>("unique-resource");
    unique_ptr<int[]> numbers = make_unique<int[]>(5);   // array version
    for (int i = 0; i < 5; ++i) numbers[i] = i * i;
    cout << "  numbers[4] = " << numbers[4] << '\n';
    unique_ptr<Resource> moved = move(r);                // ownership moves; r is now null
    cout << "  r is " << (r ? "not null" : "null") << ", moved owns " << moved->name << '\n';
}                                                        // no delete needed anywhere

// Two parts of the program genuinely share one object, so shared_ptr is the right tool here.
struct Printer { Printer() { cout << "  printer created\n"; } ~Printer() { cout << "  printer destroyed\n"; } };
struct Office { shared_ptr<Printer> p; };
struct Lab    { shared_ptr<Printer> p; };

void sharedPtrVersion() {
    cout << "[shared_ptr] shared ownership with reference counting\n";
    auto printer = make_shared<Printer>();
    cout << "  use_count after creation: " << printer.use_count() << '\n';
    Office office{printer};
    Lab lab{printer};
    cout << "  use_count after Office and Lab share it: " << printer.use_count() << '\n';
    office.p.reset();
    cout << "  use_count after Office lets go: " << printer.use_count() << '\n';
}                                                        // object destroyed when the last owner goes

int main() {
    rawPointerVersion();
    uniquePtrVersion();
    sharedPtrVersion();
    cout << "[loop] 100000 iterations with unique_ptr (check memory with Valgrind or AddressSanitizer)\n";
    long long sum = 0;
    for (int i = 0; i < 100000; ++i) { auto p = make_unique<int>(i); sum += *p; }
    cout << "  sum = " << sum << '\n';
    return 0;
}
