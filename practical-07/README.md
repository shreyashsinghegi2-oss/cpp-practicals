# Practical 07: Compile-Time Polymorphism: Overloading

**Question.** Demonstrate function overloading and operator overloading using a Complex Number or Matrix class.

**Aim.** To understand how C++ selects functions at compile time based on parameters and operator definitions.

## What was done
- `add(int,int)`, `add(double,double)` and `add(int,int,int)`: three overloads.
- `ComplexNumber` with overloaded `+`, `-`, `*` and `<<`.
- Test case: (3+2i)(1-4i) = 11 - 10i, checked by hand.

## Build and run
```bash
make practical-07/app && ./practical-07/app
```

## Sample output
```text
add(2, 3)        = 5
add(2.5, 3.5)    = 6
add(1, 2, 3)     = 6
x = 3 + 2i, y = 1 - 4i
x + y = 4 - 2i
x - y = 2 + 6i
x * y = 11 - 10i   (check: (3+2i)(1-4i) = 11 - 10i)
```

## Result / Observation
The compiler chose the correct `add` from the argument types. The overloaded operators gave the expected complex results.

## Notes
**Function overloading**: same name, different parameters, chosen at compile time. **Operator overloading**: gives an operator a meaning for our own type (`x + y` reads naturally). **Runtime polymorphism** (Practical 06) is different: the function is chosen at run time through virtual functions.

_Screenshots: add a screenshot of your own run of this program here before submission._
