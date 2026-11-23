// Practical 02: classes, access specifiers and member functions (BankAccount).
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

class BankAccount {
private:                                   // private: only member functions can change the data,
    int accountNumber;                     // so the balance can never be set to an invalid value
    string holder;                         // from outside the class.
    double balance;

public:                                    // public: the safe interface other code is allowed to use
    BankAccount(int number, const string& name, double openingBalance)
        : accountNumber(number), holder(name), balance(openingBalance < 0 ? 0 : openingBalance) {}

    bool deposit(double amount) {
        if (amount <= 0) return false;     // validation
        balance += amount;
        return true;
    }
    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        return true;
    }
    void display() const {
        cout << "Account " << accountNumber << " | " << holder << " | balance: "
             << fixed << setprecision(2) << balance << '\n';
    }
};

int main() {
    BankAccount a(1001, "Asha", 5000);
    BankAccount b(1002, "Ravi", -50);      // negative opening balance is corrected to 0

    a.display(); b.display();
    cout << "Deposit 1500 into Asha: " << (a.deposit(1500) ? "ok" : "failed") << '\n';
    cout << "Withdraw 9000 from Asha: " << (a.withdraw(9000) ? "ok" : "failed (insufficient funds)") << '\n';
    cout << "Withdraw 500 from Ravi: " << (b.withdraw(500) ? "ok" : "failed (insufficient funds)") << '\n';
    cout << "Deposit 250 into Ravi: " << (b.deposit(250) ? "ok" : "failed") << '\n';
    a.display(); b.display();
    // a.balance = 1000000;   // would NOT compile: balance is private
    return 0;
}
