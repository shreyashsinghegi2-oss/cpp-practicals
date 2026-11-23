# Practical 02: Classes, Access Specifiers and Member Functions

**Question.** Design and implement a class model for a real-world entity, such as BankAccount or Vehicle.

**Aim.** To understand how classes combine data and behaviour, and how access specifiers protect data.

## What was done
- `BankAccount` has private data: account number, holder name, balance.
- Public member functions: constructor, `deposit`, `withdraw`, `display`.
- The constructor validates the opening balance (a negative value becomes 0). `deposit` and `withdraw` reject invalid amounts.
- Two objects (`a` and `b`) are created and used from `main()`. Comments explain private and public members.

## Build and run
```bash
make practical-02/app && ./practical-02/app
```

## Sample output
```text
Account 1001 | Asha | balance: 5000.00
Account 1002 | Ravi | balance: 0.00
Deposit 1500 into Asha: ok
Withdraw 9000 from Asha: failed (insufficient funds)
Withdraw 500 from Ravi: failed (insufficient funds)
Deposit 250 into Ravi: ok
Account 1001 | Asha | balance: 6500.00
Account 1002 | Ravi | balance: 250.00
```

## Result / Observation
Both objects keep their own data. Withdrawing more than the balance fails and the balance is unchanged. Ravi's negative opening balance was corrected to 0.

## Notes
**Private** members hold the data, so no outside code can set an invalid balance. **Public** members are the safe interface. Trying `a.balance = 1000000;` from `main()` does not compile.

_Screenshots: add a screenshot of your own run of this program here before submission._
