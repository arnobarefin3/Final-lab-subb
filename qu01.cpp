#include <iostream>
#include <stdexcept>

using namespace std;

class BankAccount {
private:
    double balance;

public:
    explicit BankAccount(double initialBalance) : balance(initialBalance) {}

    void withdraw(double amount) {
        if (amount <= 0.0) {
            throw invalid_argument("Withdrawal amount must be greater than zero.");
        }
        if (amount > balance) {
            throw runtime_error("Insufficient funds for requested withdrawal.");
        }
        balance -= amount;
        cout << "Withdrew " << amount << ". Remaining balance: " << balance << "\n";
    }

    double getBalance() const { return balance; }
};

int main() {
    BankAccount account(5000.0);
    double attempts[] = {-150.0, 7500.0, 1200.0};

    for (double amt : attempts) {
        try {
            cout << "Attempting withdrawal of " << amt << ": ";
            account.withdraw(amt);
        } catch (const invalid_argument& e) {
            cout << "Invalid Input: " << e.what() << "\n";
        } catch (const runtime_error& e) {
            cout << "Transaction Failed: " << e.what() << "\n";
        } catch (...) {
            cout << "Unknown error occurred during withdrawal.\n";
        }
    }

    return 0;
}