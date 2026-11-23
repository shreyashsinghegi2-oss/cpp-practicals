// Practical 07: compile-time polymorphism: function overloading and operator overloading.
#include <iostream>
using namespace std;

// Function overloading: same name, different parameter lists. The compiler picks one.
int add(int a, int b) { return a + b; }
double add(double a, double b) { return a + b; }
int add(int a, int b, int c) { return a + b + c; }

class ComplexNumber {
    double re, im;
public:
    ComplexNumber(double r = 0, double i = 0) : re(r), im(i) {}
    ComplexNumber operator+(const ComplexNumber& o) const { return {re + o.re, im + o.im}; }
    ComplexNumber operator-(const ComplexNumber& o) const { return {re - o.re, im - o.im}; }
    ComplexNumber operator*(const ComplexNumber& o) const {          // (a+bi)(c+di) = (ac-bd) + (ad+bc)i
        return {re * o.re - im * o.im, re * o.im + im * o.re};
    }
    friend ostream& operator<<(ostream& os, const ComplexNumber& c) {
        return os << c.re << (c.im < 0 ? " - " : " + ") << (c.im < 0 ? -c.im : c.im) << 'i';
    }
};

int main() {
    cout << "add(2, 3)        = " << add(2, 3) << '\n';
    cout << "add(2.5, 3.5)    = " << add(2.5, 3.5) << '\n';
    cout << "add(1, 2, 3)     = " << add(1, 2, 3) << '\n';

    ComplexNumber x(3, 2), y(1, -4);
    cout << "x = " << x << ", y = " << y << '\n';
    cout << "x + y = " << x + y << '\n';
    cout << "x - y = " << x - y << '\n';
    cout << "x * y = " << x * y << "   (check: (3+2i)(1-4i) = 11 - 10i)\n";
    return 0;
}
