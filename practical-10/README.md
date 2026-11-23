# Practical 10: Custom Exceptions: Banking Transaction

**Question.** Create a custom exception hierarchy and throw/catch specific exceptions in a banking transaction program.

**Aim.** To practise reporting application-specific failures and handling different errors in a controlled way.

## What was done
- `TransactionError` derives from `std::exception`; `InvalidAmount` and `InsufficientFunds` derive from it.
- `withdraw` throws `InvalidAmount` for a non-positive amount and `InsufficientFunds` when the amount is more than the balance.
- Each exception type is caught separately in `attempt()`.
- The balance changes only after all checks pass, so a failed transfer changes nothing (see the balances after each failed transfer).

## Build and run
```bash
make practical-10/app && ./practical-10/app
```

## Sample output
```text
transfer 300: success
   balances -> A-1: 700.00, B-2: 500.00
transfer 5000: FAILED (insufficient funds: balance 700.000000, requested 5000.000000, short by 4300.00)
   balances -> A-1: 700.00, B-2: 500.00
transfer -50: FAILED (invalid amount: -50.000000)
   balances -> A-1: 700.00, B-2: 500.00
transfer 700: success
   balances -> A-1: 0.00, B-2: 1200.00
```

## Result / Observation
Successful transfers update both balances. The two failed transfers left the balances at 700.00 and 500.00. The last transfer takes the account to exactly 0.00.

## Notes
`InvalidAmount`: the request itself is wrong (zero or negative). `InsufficientFunds`: the request is valid but the account cannot cover it; it also reports the shortfall.

_Screenshots: add a screenshot of your own run of this program here before submission._
