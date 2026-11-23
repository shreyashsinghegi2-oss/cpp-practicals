# Practical 05: Single and Multilevel Inheritance

**Question.** Implement a university-management example using inheritance: Person → Student → GraduateStudent.

**Aim.** To understand base and derived classes and how data and behaviour can be reused.

## What was done
- `Person` (name, age) is the base class.
- `Student` derives from `Person` (student ID, course): **single inheritance**.
- `GraduateStudent` derives from `Student` (research topic, supervisor): **multilevel inheritance**.
- Constructors call the base-class constructor; `display()` calls the base `display()` and adds its own fields.

## Build and run
```bash
make practical-05/app && ./practical-05/app
```

## Sample output
```text
--- Student (single inheritance) ---
Name: Meera, Age: 19
Student ID: 2101, Course: B.Tech CSE

--- GraduateStudent (multilevel inheritance) ---
Name: Arjun, Age: 24
Student ID: 9005, Course: M.Tech CSE
Research: Verified financial calculators, Supervisor: Prof. Rao (inherited name used here: Arjun)
```

### Inheritance diagram
```mermaid
classDiagram
  Person <|-- Student
  Student <|-- GraduateStudent
  class Person { #name  #age  +display() }
  class Student { #studentId  #course  +display() }
  class GraduateStudent { -researchTopic  -supervisor  +display() }
```

## Result / Observation
A `GraduateStudent` object has the members of all three classes. The protected member `name` is usable inside the derived class but not from `main()`.

## Notes
`protected` members are visible to derived classes but hidden from the outside.

_Screenshots: add a screenshot of your own run of this program here before submission._
