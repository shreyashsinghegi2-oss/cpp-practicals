// Practical 03: constructors and the Rule of Five, using a class that owns a dynamic int array.
#include <iostream>
#include <utility>
using namespace std;

class IntArray {
    int* data_;
    size_t size_;

public:
    IntArray() : data_(nullptr), size_(0) { cout << "default ctor\n"; }

    IntArray(size_t size, int fill) : data_(new int[size]), size_(size) {   // parameterized constructor
        for (size_t i = 0; i < size_; ++i) data_[i] = fill;
        cout << "parameterized ctor (size " << size_ << ")\n";
    }

    // 1. Destructor: releases the owned resource.
    ~IntArray() { delete[] data_; cout << "destructor (size " << size_ << ")\n"; }

    // 2. Copy constructor: DEEP copy, the new object gets its own array.
    IntArray(const IntArray& other) : data_(new int[other.size_]), size_(other.size_) {
        for (size_t i = 0; i < size_; ++i) data_[i] = other.data_[i];
        cout << "copy ctor\n";
    }

    // 3. Copy assignment: deep copy; self-assignment safe; old array released.
    IntArray& operator=(const IntArray& other) {
        cout << "copy assignment\n";
        if (this == &other) return *this;
        int* fresh = new int[other.size_];
        for (size_t i = 0; i < other.size_; ++i) fresh[i] = other.data_[i];
        delete[] data_;
        data_ = fresh; size_ = other.size_;
        return *this;
    }

    // 4. Move constructor: steals the pointer, leaves the source empty.
    IntArray(IntArray&& other) noexcept : data_(other.data_), size_(other.size_) {
        other.data_ = nullptr; other.size_ = 0;
        cout << "move ctor\n";
    }

    // 5. Move assignment: releases own array, takes ownership of the other one.
    IntArray& operator=(IntArray&& other) noexcept {
        cout << "move assignment\n";
        if (this != &other) {
            delete[] data_;
            data_ = other.data_; size_ = other.size_;
            other.data_ = nullptr; other.size_ = 0;
        }
        return *this;
    }

    void set(size_t i, int v) { if (i < size_) data_[i] = v; }
    size_t size() const { return size_; }
    void print(const char* label) const {
        cout << label << " [" << size_ << "]:";
        for (size_t i = 0; i < size_; ++i) cout << ' ' << data_[i];
        cout << '\n';
    }
};

int main() {
    IntArray a;                              // default ctor
    IntArray b(3, 7);                        // parameterized ctor
    b.set(1, 99);
    IntArray c(b);                           // copy ctor
    c.set(0, -1);                            // changing the copy must not change b
    b.print("b"); c.print("c");
    a = b;                                   // copy assignment
    a.print("a");
    IntArray d(move(b));                     // move ctor: b is now empty
    b.print("b after move"); d.print("d");
    IntArray e(2, 5);
    e = move(c);                             // move assignment
    e.print("e"); c.print("c after move");
    return 0;                                // destructors run in reverse order of creation
}
