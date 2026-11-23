// Practical 10: custom exception hierarchy for a banking transaction program.
#include <exception>
#include <iomanip>
#include <iostream>
#include <string>
using namespace std;

class TransactionError : public exception {         // base of our own hierarchy
    string msg_;
public:
    explicit TransactionError(string m) : msg_(move(m)) {}
    const char* what() const noexcept override { return msg_.c_str(); }
};
class InvalidAmount : public TransactionError {      // thrown for amount <= 0
public:
    explicit InvalidAmount(double amount) : TransactionError("invalid amount: " + to_string(amount)) {}
};
class InsufficientFunds : public TransactionError {  // thrown when amount > balance
    double shortfall_;
public:
    InsufficientFunds(double balance, double amount)
        : TransactionError("insufficient funds: balance " + to_string(balance) + ", requested " + to_string(amount)),
          shortfall_(amount - balance) {}
    double shortfall() const { return shortfall_; }
};

class Account {
    string id_;
    double balance_;
public:
    Account(string id, double balance) : id_(move(id)), balance_(balance) {}
    void withdraw(double amount) {
        if (amount <= 0) throw InvalidAmount(amount);
        if (amount > balance_) throw InsufficientFunds(balance_, amount);
        balance_ -= amount;                           // balance changes only AFTER all checks pass
    }
    void deposit(double amount) {
        if (amount <= 0) throw InvalidAmount(amount);
        balance_ += amount;
    }
    void transfer(Account& to, double amount) {
        withdraw(amount);                             // may throw: then deposit never runs
        to.deposit(amount);
    }
    double balance() const { return balance_; }
    const string& id() const { return id_; }
};

void attempt(const string& what, Account& from, Account& to, double amount) {
    cout << what << ": ";
    try {
        from.transfer(to, amount);
        cout << "success\n";
    } catch (const InsufficientFunds& e) {
        cout << "FAILED (" << e.what() << ", short by " << e.shortfall() << ")\n";
    } catch (const InvalidAmount& e) {
        cout << "FAILED (" << e.what() << ")\n";
    } catch (const TransactionError& e) {              // any other transaction problem
        cout << "FAILED (" << e.what() << ")\n";
    }
    cout << fixed << setprecision(2) << "   balances -> " << from.id() << ": " << from.balance()
         << ", " << to.id() << ": " << to.balance() << '\n';
}

int main() {
    Account a("A-1", 1000), b("B-2", 200);
    attempt("transfer 300", a, b, 300);
    attempt("transfer 5000", a, b, 5000);              // balances must not change
    attempt("transfer -50", a, b, -50);                // balances must not change
    attempt("transfer 700", a, b, 700);                // exactly the remaining balance
    return 0;
}
