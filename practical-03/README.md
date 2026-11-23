# Practical 03: Constructors and Rule of Five

**Question.** Implement a class that demonstrates default, parameterized, copy and move constructors, and the Rule of Five.

**Aim.** To understand object creation, copying, moving and safe management of an owned resource.

## What was done
- `IntArray` owns a dynamically allocated `int` array.
- Default and parameterized constructors.
- Copy constructor and copy assignment do a **deep copy** (changing the copy does not change the original: `c.set(0,-1)` leaves `b` unchanged).
- Move constructor and move assignment transfer ownership and leave the source empty (`b after move [0]`).
- Destructor releases the array. Comments explain all five members.

## Build and run
```bash
make practical-03/app && ./practical-03/app
valgrind --leak-check=full ./practical-03/app
```

## Sample output
```text
default ctor
parameterized ctor (size 3)
copy ctor
b [3]: 7 99 7
c [3]: -1 99 7
copy assignment
a [3]: 7 99 7
move ctor
b after move [0]:
d [3]: 7 99 7
parameterized ctor (size 2)
move assignment
e [3]: -1 99 7
c after move [0]:
destructor (size 3)
destructor (size 3)
destructor (size 0)
destructor (size 0)
destructor (size 3)
```

### Valgrind (`--leak-check=full`)
```text
HEAP SUMMARY:
    in use at exit: 0 bytes in 0 blocks
  total heap usage: 6 allocs, 6 frees, 77,868 bytes allocated

All heap blocks were freed -- no leaks are possible

For lists of detected and suppressed errors, rerun with: -s
ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
```

## Result / Observation
All five Rule-of-Five members run as expected. Valgrind reports `All heap blocks were freed -- no leaks are possible` and `0 errors`.

## Notes
The Rule of Five: destructor, copy constructor, copy assignment, move constructor, move assignment. The default and parameterized constructors are additional constructor forms.

_Screenshots: add a screenshot of your own run of this program here before submission._
