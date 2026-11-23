# Practical 04: RAII and Smart Pointers

**Question.** Replace suitable raw new/delete usage with std::unique_ptr and std::shared_ptr. Compare behaviour and check for memory leaks.

**Aim.** To learn how RAII ties resource lifetime to object lifetime and reduces manual memory-management errors.

## What was done
- Raw pointer version: `new` and a manual `delete` (a leak if an early return or exception skipped the `delete`).
- `unique_ptr` demo: one owner, array version, ownership moved with `std::move`; released automatically.
- `shared_ptr` demo: `Office` and `Lab` genuinely share one `Printer`; `use_count` shows 1, then 3, then 2.
- 100,000 loop iterations with `unique_ptr`, checked with Valgrind and AddressSanitizer.

## Build and run
```bash
make practical-04/app && ./practical-04/app
valgrind --leak-check=full ./practical-04/app
g++ -std=c++17 -g -fsanitize=address,undefined practical-04/main.cpp -o p04_asan && ./p04_asan
```

## Sample output
```text
[raw] manual new/delete
  acquire raw-resource
  release raw-resource
[unique_ptr] one owner, released automatically at end of scope
  acquire unique-resource
  numbers[4] = 16
  r is null, moved owns unique-resource
  release unique-resource
[shared_ptr] shared ownership with reference counting
  printer created
  use_count after creation: 1
  use_count after Office and Lab share it: 3
  use_count after Office lets go: 2
  printer destroyed
[loop] 100000 iterations with unique_ptr (check memory with Valgrind or AddressSanitizer)
  sum = 4999950000
```

### Memory checks
```text
Valgrind: All heap blocks were freed -- no leaks are possible; ERROR SUMMARY: 0 errors
AddressSanitizer + UBSan: no errors reported
```

## Result / Observation
Memory checks found no leaks or invalid accesses. Tool and conditions: Valgrind and AddressSanitizer with g++ 13.3 on Ubuntu 24.04; results depend on the system and workload.

## Notes
| | raw pointer | `unique_ptr` | `shared_ptr` |
|---|---|---|---|
| Owners | one (by convention) | exactly one | many (reference counted) |
| Release | manual `delete` | automatic | when the last owner goes |
| Copy | easy to double-free | not copyable (move only) | copyable, count goes up |

Use `unique_ptr` by default; use `shared_ptr` only when ownership is truly shared.

_Screenshots: add a screenshot of your own run of this program here before submission._
