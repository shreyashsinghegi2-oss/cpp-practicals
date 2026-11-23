# C++ Practicals

Solutions to the **C++ Programming Practical Manual** (RSSOFTTECS Solutions Pvt. Ltd.): 12 practicals covering
classes, constructors and the Rule of Five, RAII and smart pointers, inheritance, polymorphism, templates,
exceptions, file I/O, and a finance mini project.

Student: Shreyash Singh

| # | Practical | Folder |
|---|---|---|
| 01 | GitHub setup and C++ fundamentals | [practical-01](practical-01) |
| 02 | Classes, access specifiers and member functions | [practical-02](practical-02) |
| 03 | Constructors and Rule of Five | [practical-03](practical-03) |
| 04 | RAII and smart pointers | [practical-04](practical-04) |
| 05 | Single and multilevel inheritance | [practical-05](practical-05) |
| 06 | Runtime polymorphism and abstract classes | [practical-06](practical-06) |
| 07 | Compile-time polymorphism: overloading | [practical-07](practical-07) |
| 08 | Singleton design pattern | [practical-08](practical-08) |
| 09 | Generic stack using templates | [practical-09](practical-09) |
| 10 | Custom exceptions: banking transaction | [practical-10](practical-10) |
| 11 | CSV student records using file I/O | [practical-11](practical-11) |
| 12 | Mini project: Personal Finance Manager (Library Management System also provided in [alternatives](alternatives/library-management)) | [practical-12](practical-12) |

Every folder has `main.cpp` and a `README.md` with the question, aim, what was done, how to run it, real sample output,
and an observation.

## Requirements
g++ (C++17), `make`. Optional for the memory checks: Valgrind, or AddressSanitizer (`-fsanitize=address`).

## Build and run
```bash
make                      # builds every practical with -std=c++17 -Wall -Wextra -pedantic
./practical-02/app        # run one practical
make practical-12/app     # build one practical
make clean
```
Practical 01 reads input: `printf 'Asha Verma\n19\n82.5\n' | ./practical-01/app`.
Practical 11 and 12 write their data files in the folder you run them from, so run them inside their own folder.

## Tested with
g++ 13.3 on Ubuntu 24.04. All programs compile without warnings. Valgrind `--leak-check=full` reports no leaks
or errors for practicals 03, 04 and 12; AddressSanitizer and UBSan report nothing for practical 04.

## Git workflow
Each practical is committed separately with a meaningful message, for example `Add Rule of Five demo (practical 03)`.
