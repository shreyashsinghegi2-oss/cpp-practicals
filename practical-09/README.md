# Practical 09: Generic Stack Using Templates

**Question.** Write a generic Stack or Queue class using templates and test it with int, float and std::string values.

**Aim.** To understand generic programming and how one class can work with multiple data types.

## What was done
- `Stack<T>` stores items in a `std::vector<T>`.
- Operations: `push`, `pop`, `top`, `empty`, `size`.
- `pop` and `top` on an empty stack throw `std::out_of_range` (the invalid operation is handled clearly).
- Tested with `int`, `float` and `std::string`; each test also covers the empty-container case.

## Build and run
```bash
make practical-09/app && ./practical-09/app
```

## Sample output
```text
--- Stack<int> ---
push 10 (size 1)
push 20 (size 2)
push 30 (size 3)
top 30, pop
top 20, pop
top 10, pop
caught: pop from an empty stack
--- Stack<float> ---
push 1.5 (size 1)
push 2.25 (size 2)
top 2.25, pop
top 1.5, pop
caught: pop from an empty stack
--- Stack<string> ---
push alpha (size 1)
push beta (size 2)
push gamma (size 3)
top gamma, pop
top beta, pop
top alpha, pop
caught: pop from an empty stack
```

## Result / Observation
Normal use works for all three types and popping from an empty stack is reported with a message.

## Notes
Without templates we would write three nearly identical classes (`IntStack`, `FloatStack`, `StringStack`). The compiler generates each version from the one template.

_Screenshots: add a screenshot of your own run of this program here before submission._
