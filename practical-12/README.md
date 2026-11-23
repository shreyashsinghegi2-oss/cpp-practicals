# Practical 12: Mini Project: Personal Finance Manager

**Question.** Build a console-based application that combines OOP, STL, exception handling, file I/O and Git-based collaboration.

**Aim.** To apply concepts from the course in a small, complete application that solves a real-world problem.

## Project
* **Users:** a person who wants to track income and spending and see how much they save.
* **Problem:** money goes out without a clear picture of where it went, and loan or investment numbers are easy to get wrong by hand.
* **Note:** this is a finance project of the author's own choice. The manual lists Library, Inventory and Student Portal as options; the Library Management System option is also provided in [`../alternatives/library-management`](../alternatives/library-management). Confirm with your instructor which one to submit.

## Features
* Add income and expense transactions (date, category, amount, note); list them.
* Monthly category budgets, with an **OVER BUDGET** warning in the report.
* Report: total income, total expense, savings, savings rate and spending by category (highest first).
* Calculators: loan **EMI** and **SIP** future value, using the standard formulas.
* Save to and load from a CSV file; bad lines are skipped and counted.
* Amounts are validated (no negatives, letters or more than 2 decimals) and shown with Indian digit grouping (`Rs 12,34,567.50`).

## Concepts used (as the manual asks)
| Concept | Where |
|---|---|
| Encapsulation | `FinanceManager` keeps its data private and offers a small public interface |
| Inheritance and polymorphism | abstract `Transaction` -> `Income`, `Expense`; `signedAmount()` is virtual |
| STL | `std::vector<unique_ptr<Transaction>>`, `std::map` for budgets and category totals, `std::sort` |
| Exception handling | `FinanceError` with `InvalidAmount`, `InvalidDate`, `InvalidInput`, `FileError` |
| File I/O | CSV save and load with quoting for commas and quotes |
| Money as integers | amounts are stored in paise (`long long`), so sums have no floating-point rounding error |

## UML class diagram
```mermaid
classDiagram
  class Transaction {
    <<abstract>>
    #id_
    #date_
    #category_
    #amount_ : Paise
    #note_
    +type() string*
    +signedAmount() Paise*
  }
  class Income { +type() +signedAmount() }
  class Expense { +type() +signedAmount() }
  class FinanceManager {
    -items_ : vector~unique_ptr~Transaction~~
    -budgets_ : map~string,Paise~
    +add()
    +setBudget()
    +totalIncome()
    +totalExpense()
    +savings()
    +report()
    +save()
    +load()
  }
  class FinanceError
  Transaction <|-- Income
  Transaction <|-- Expense
  FinanceManager o-- Transaction
  FinanceError <|-- InvalidAmount
  FinanceError <|-- InvalidDate
  FinanceError <|-- InvalidInput
  FinanceError <|-- FileError
```

## Build and run
```bash
make practical-12/app
cd practical-12
./app            # interactive menu
./app --demo     # scripted demonstration with normal and error cases
./app --selftest # automatic checks
```

## Sample output (`./app --demo`)
```text
=== DEMO: normal cases ===
1   2026-11-01  income   Salary            Rs 50,000.00  November salary
2   2026-11-10  income   Freelance         Rs 12,500.50  website project
3   2026-11-02  expense  Rent              Rs 15,000.00  
4   2026-11-05  expense  Food               Rs 6,200.75  groceries, dining
5   2026-11-12  expense  Travel             Rs 2,300.00  
6   2026-11-20  expense  Food               Rs 3,100.25  

Income:  Rs 62,500.50
Expense: Rs 26,601.00
Savings: Rs 35,899.50  (savings rate 57.4%)
Spending by category (highest first):
  Rent              Rs 15,000.00   budget Rs 15,000.00   within budget
  Food               Rs 9,301.00   budget Rs 8,000.00   OVER BUDGET by Rs 1,301.00
  Travel             Rs 2,300.00   budget Rs 2,000.00   OVER BUDGET by Rs 300.00

=== DEMO: calculators ===
EMI for Rs 10,00,000 at 8.5% for 240 months: Rs 8,678.23
SIP of Rs 10,000/month at 12% for 15 years (180 months) grows to: Rs 50,45,760.00
Total invested in that SIP: Rs 18,00,000.00

saved 6 transactions to finance_demo.csv
reloaded 6 transactions, 0 bad line(s) skipped; savings Rs 35,899.50

=== DEMO: error cases ===
negative amount: ERROR -> invalid amount: '-50'
amount with letters: ERROR -> invalid amount: '12abc'
three decimal places: ERROR -> invalid amount: '10.555'
bad date: ERROR -> invalid date (use YYYY-MM-DD): '21-11-2026'
unknown type: ERROR -> invalid input: type must be income or expense
EMI with zero months: ERROR -> invalid input: principal, months must be positive and rate not negative
load a missing file: ERROR -> file error: cannot open no_such_file.csv
```

## Self-test
```text
selftest: all checks passed
```
The self-test checks money parsing and Indian grouping, the EMI result (Rs 8,678.23 for Rs 10,00,000 at 8.5% for 240 months), the SIP formula against a month-by-month calculation, totals and savings rate, date validation, and CSV save/load round trip.

## Sample data
[`sample_finance.csv`](sample_finance.csv) is the file written by the demo (amounts in paise). The note `groceries, dining` contains a comma and is stored in quotes.

## Result / Observation
Normal and error cases behave as designed. The report shows savings of Rs 35,899.50 (57.4%) for the demo data, flags Food and Travel as over budget, and the data survives a save and reload. Invalid amounts, dates, types and missing files give clear messages instead of crashing. Valgrind reports no errors for the demo and the self-test.

## Final checklist (from the manual)
- [x] Source code compiles (`-Wall -Wextra -pedantic`, no warnings) and the main features work
- [x] README explains the project, features, build and run steps
- [x] UML class diagram matches the classes
- [x] Sample data and output included
- [ ] GitHub repository with meaningful commits (you push it)
- [ ] You can explain classes, STL, file handling and exception handling

_Screenshots: add a screenshot of your own run before submission._
