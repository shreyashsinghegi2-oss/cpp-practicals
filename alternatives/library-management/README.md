# Alternative mini project: Library Management System (manual option A)

This is the manual's recommended option. The main submission for practical 12 is the Personal Finance Manager in `../../practical-12`.

**Question.** Build a console-based application that combines OOP, STL, exception handling, file I/O and Git-based collaboration.

**Aim.** To apply concepts from the course in a small, complete application that solves a real-world problem.

## What was done
- **Option A: Library Management System** (the recommended option). Users: a librarian. Problem: keep track of books and who has them.
- Classes: abstract `Item` → `Book`, and `Library` (owns a `std::map<int, Book>`). Exceptions: `LibraryError` with `BookNotFound`, `BookUnavailable`, `NotIssued`, `InvalidInput`, `FileError`.
- Features: add, list, search, issue, return, save, load.
- Encapsulation (private members), inheritance + polymorphism (`Item::describe()` is virtual), STL `map` and `vector`, custom exceptions, CSV save/load with quoting for commas, input validation.
- Three modes: interactive menu, `--demo` and `--selftest`.

## Build and run
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -O2 main.cpp -o app
./app            # interactive menu
./app --demo     # scripted demonstration
./app --selftest # automatic checks
```

## Sample output
```text
=== DEMO: normal cases ===
1   The C++ Programming Language            Bjarne Stroustrup     available
2   Clean Code                              Robert C. Martin      available
3   Effective Modern C++, 2nd printing      Scott Meyers          available
search 'c++': 2 result(s)
  1   The C++ Programming Language            Bjarne Stroustrup     available
  3   Effective Modern C++, 2nd printing      Scott Meyers          available
issued book 2
1   The C++ Programming Language            Bjarne Stroustrup     available
2   Clean Code                              Robert C. Martin      issued
3   Effective Modern C++, 2nd printing      Scott Meyers          available
returned book 2
saved 3 books to books_demo.csv

=== DEMO: reload from file ===
loaded 3 books, 0 bad line(s) skipped
1   The C++ Programming Language            Bjarne Stroustrup     issued
2   Clean Code                              Robert C. Martin      available
3   Effective Modern C++, 2nd printing      Scott Meyers          available

=== DEMO: error cases ===
issue book 1 again: ERROR -> 'The C++ Programming Language' is already issued
return book 2 (not issued): ERROR -> 'Clean Code' was not issued
issue unknown book 99: ERROR -> no book with id 99
add book with empty title: ERROR -> invalid input: title and author must not be empty
load missing file: ERROR -> file error: cannot open does_not_exist.csv

selftest: all checks passed
```

### UML class diagram
```mermaid
classDiagram
  class Item {
    <<abstract>>
    #id_
    #title_
    +id()
    +title()
    +describe()* string
  }
  class Book {
    -author_
    -available_
    +issue()
    +giveBack()
    +describe() string
  }
  class Library {
    -books_ : map~int,Book~
    -nextId_
    +add()
    +find()
    +search()
    +issue()
    +giveBack()
    +save()
    +load()
  }
  class LibraryError
  Item <|-- Book
  Library o-- Book
  LibraryError <|-- BookNotFound
  LibraryError <|-- BookUnavailable
  LibraryError <|-- NotIssued
  LibraryError <|-- InvalidInput
  LibraryError <|-- FileError
```

### Sample data
`sample_books.csv` is the file written by the demo. The third title contains a comma and is stored in quotes, which the loader reads back correctly.

### Checks
* `./app --selftest` passes; the same run under Valgrind shows 0 errors.
* The demo shows normal cases (add, search, issue, return, save, reload) and error cases (issue twice, return a book that is not issued, unknown id, empty title, missing file).

## Result / Observation
Normal and error cases behave as designed. State survives save and reload. Errors are reported with a clear message and never crash the program.

## Notes
Final checklist from the manual: compiles; README; UML diagram matches the classes; sample data and output; GitHub repo with meaningful commits; explain classes, STL, file handling and exceptions.

_Screenshots: add a screenshot of your own run of this program here before submission._
