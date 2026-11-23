# Practical 08: Singleton Design Pattern

**Question.** Implement either the Singleton or Factory design pattern in C++ and discuss its use case and trade-offs.

**Aim.** To practise applying a common object-creation design pattern instead of creating objects without a clear structure.

## What was done
- Chosen pattern: **Singleton**, because application settings should exist exactly once.
- `AppSettings` has a private constructor, deleted copy operations and a static `instance()` (created on first use, thread-safe since C++11).
- Two references and another function all see the same object and the same changes.

## Build and run
```bash
make practical-08/app && ./practical-08/app
```

## Sample output
```text
AppSettings created (only once)
same object? yes
b sees theme = dark, font = 16
other function sees theme = dark, font = 16
```

### Class diagram
```mermaid
classDiagram
  class AppSettings {
    -theme
    -fontSize
    -AppSettings()
    +instance() AppSettings&
    +setTheme()
    +setFontSize()
  }
```
### Use case and trade-off
* **Use case:** settings that must be shared by the whole program.
* **Benefit:** one controlled instance, so every part of the program sees the same values.
* **Trade-off:** it is global state, so it hides dependencies and makes unit testing harder.

## Result / Observation
`a` and `b` are the same object (`same object? yes`), and a change through `a` is visible through `b`. The constructor message appears only once.

## Notes
Only one pattern is implemented, as the manual asks.

_Screenshots: add a screenshot of your own run of this program here before submission._
