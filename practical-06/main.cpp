// Practical 06: runtime polymorphism with an abstract Shape class.
#include <iostream>
#include <iomanip>
#include <memory>
#include <vector>
#include <string>
#include <cmath>
using namespace std;

class Shape {
public:
    virtual double area() const = 0;               // pure virtual: Shape is abstract
    virtual string name() const = 0;
    virtual ~Shape() = default;                    // virtual destructor: derived parts are destroyed correctly
};

class Circle : public Shape {
    double r;
public:
    explicit Circle(double radius) : r(radius) {}
    double area() const override { return M_PI * r * r; }
    string name() const override { return "Circle"; }
};

class Rectangle : public Shape {
    double w, h;
public:
    Rectangle(double width, double height) : w(width), h(height) {}
    double area() const override { return w * h; }
    string name() const override { return "Rectangle"; }
};

class Triangle : public Shape {
    double b, h;
public:
    Triangle(double base, double height) : b(base), h(height) {}
    double area() const override { return 0.5 * b * h; }
    string name() const override { return "Triangle"; }
};

int main() {
    // Shape s;   // would NOT compile: cannot create an object of an abstract class
    vector<unique_ptr<Shape>> shapes;
    shapes.push_back(make_unique<Circle>(3.0));
    shapes.push_back(make_unique<Rectangle>(4.0, 5.0));
    shapes.push_back(make_unique<Triangle>(6.0, 2.5));

    cout << fixed << setprecision(2);
    for (const auto& s : shapes)                    // the call is resolved at RUN time through the vtable
        cout << s->name() << " area = " << s->area() << '\n';
    return 0;
}
