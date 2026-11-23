# Practical 06: Runtime Polymorphism and Abstract Classes

**Question.** Create an abstract Shape class and implement Circle, Rectangle and Triangle with an area() function.

**Aim.** To demonstrate how a base-class interface can be used to call the correct derived-class function at runtime.

## What was done
- `Shape` has a pure virtual `area()` and a virtual destructor.
- `Circle`, `Rectangle` and `Triangle` implement `area()`.
- The objects are stored in a `vector<unique_ptr<Shape>>` and `area()` is called through the base interface.

## Build and run
```bash
make practical-06/app && ./practical-06/app
```

## Sample output
```text
Circle area = 28.27
Rectangle area = 20.00
Triangle area = 7.50
```

## Result / Observation
Each call runs the version of `area()` that belongs to the real object: 28.27 (circle r=3), 20.00 (4x5 rectangle), 7.50 (triangle 6, 2.5).

## Notes
`Shape s;` does not compile because `Shape` is abstract. A **virtual function** is chosen at run time through the object's vtable, so the same code works for every shape. The **virtual destructor** makes sure the derived object is destroyed correctly when deleted through a `Shape` pointer.

_Screenshots: add a screenshot of your own run of this program here before submission._
