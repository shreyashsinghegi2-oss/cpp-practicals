# Practical 01: GitHub Setup and C++ Fundamentals

**Question.** Create a GitHub repository and write a C++ program that demonstrates data types, constants, variables, operators and input/output.

**Aim.** To practise basic C++ syntax and learn how to track code changes using Git and GitHub.

## What was done
- Declared variables of types `string`, `int`, `double`, `char` and `bool`, and two `const` values (`PASS_MARK`, `MAX_MARKS`).
- Read input with `getline` and `cin`.
- Used arithmetic (`/`, `*`, `+`, `%`), relational (`>=`, `<=`) and logical (`&&`) operators.
- Displayed the input and the calculated result with `cout`.
- This repository is the GitHub repository (`cpp-practicals`); each practical is a commit.

## Build and run
```bash
cd practical-01 && make -C .. practical-01/app && ./app
```

Sample input:
```text
Asha Verma
19
82.5
```

## Sample output
```text
Enter your name: Enter your age: Enter your marks out of 100: 
--- Result ---
Name: Asha Verma
Age: 19 (in five years: 24, age % 2 = 1)
Marks: 82.5 -> 82.5%
Grade: A
Passed: yes
sizeof(int)=4 sizeof(double)=8 sizeof(char)=1 sizeof(bool)=1
```

## Result / Observation
The program compiled without warnings (`-Wall -Wextra -pedantic`). For the sample input the percentage is 82.5, the grade is A and the result is a pass. `sizeof` shows the size of each type on this machine (int 4, double 8, char 1, bool 1 bytes).

## Notes
A `const` variable cannot be changed after initialisation, so the compiler stops accidental changes. `%` works only on integers.

_Screenshots: add a screenshot of your own run of this program here before submission._
