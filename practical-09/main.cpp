// Practical 09: generic Stack using templates, tested with int, float and std::string.
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

template <typename T>
class Stack {
    vector<T> items_;                              // an STL container does the storage
public:
    void push(const T& value) { items_.push_back(value); }
    void pop() {
        if (items_.empty()) throw out_of_range("pop from an empty stack");
        items_.pop_back();
    }
    const T& top() const {
        if (items_.empty()) throw out_of_range("top of an empty stack");
        return items_.back();
    }
    bool empty() const { return items_.empty(); }
    size_t size() const { return items_.size(); }
};

template <typename T>
void demo(const string& label, const vector<T>& values) {
    cout << "--- Stack<" << label << "> ---\n";
    Stack<T> s;
    for (const T& v : values) { s.push(v); cout << "push " << v << " (size " << s.size() << ")\n"; }
    while (!s.empty()) { cout << "top " << s.top() << ", pop\n"; s.pop(); }
    try { s.pop(); }                                // empty-container test
    catch (const out_of_range& e) { cout << "caught: " << e.what() << '\n'; }
}

int main() {
    demo<int>("int", {10, 20, 30});
    demo<float>("float", {1.5f, 2.25f});
    demo<string>("string", {"alpha", "beta", "gamma"});
    return 0;                                       // one template replaced three separate classes
}
