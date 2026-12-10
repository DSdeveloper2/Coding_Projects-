#include <fstream>
#include <limits>
#include <iostream>
#include <string>

class BankAccount {
private:
    double balance = 0.0;
    std::string owner;
    

public:
    BankAccount(std::string accountOwner, double initialBalance);
    double getBalance() const;
    std::string getOwner() const;
    void deposit(double amount);
    void withdraw(double amount);
    void saveAccount() const;
    void loadAccount();
};

BankAccount::BankAccount(std::string accountOwner, double initialBalance) {
    owner = accountOwner;

    if (initialBalance >= 0) {
        balance = initialBalance;
    }
    else {
        balance = 0.0;
    }
}

double BankAccount::getBalance() const {
        return balance;
    }
    std::string BankAccount::getOwner() const{
        return owner;
    }
void BankAccount::deposit(double amount) {
    if (amount > 0) {
        balance += amount;
        std::cout << "Deposit successful!\n";
    }
    else {
        std::cout << "Invalid deposit amount!\n";
    }
}

void BankAccount::withdraw(double amount) {
    if (amount <= 0) {
        std::cout << "Invalid withdrawal amount!\n";
    }
    else if (amount > balance) {
        std::cout << "Insufficient funds!\n";
    }
    else {
        balance -= amount;
        std::cout << "Withdrawal successful!\n";
    }
}

void BankAccount::saveAccount() const {
    std::ofstream file("account.txt");
    if (file.is_open()) {
        file << owner << "\n";
        file << balance << "\n";
        file.close();
    }
    else {
        std::cout << "Unable to save account!\n";
    }
}

void BankAccount::loadAccount() {
    std::ifstream file("account.txt");
    
    if (file.is_open()) {
        std::getline(file, owner);
        file >> balance;
        file.close();
    }
}


int main() {
    BankAccount account("David", 100.0);
    account.loadAccount();

    int choice = 0;

    while (choice != 4) {
        std::cout << "\n===== Banking System =====\n";
        std::cout << "1. Check balance\n";
        std::cout << "2. Deposit money\n";
        std::cout << "3. Withdraw money\n";
        std::cout << "4. Exit\n";
        std::cout << "Choose an option: ";
    if (!(std::cin >> choice)) {
        std::cout << "Invalid input! Enter a number.\n";

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );
        
        continue;
    }

        switch (choice) {
            case 1:
                std::cout << "Balance: $" << account.getBalance() << "\n";
                break;

            case 2: {
            double amount;

            std::cout << "Enter deposit amount: $";

            if (!(std::cin >> amount)) {
                std::cout << "Invalid input!\n";
                std::cin.clear();
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n'
                );
                break;
            }
            
            account.deposit(amount);
            break;
        }

            case 3: {
                double amount;
                std::cout << "Withdrawal selected!\n";
            
                if (!(std::cin >> amount)) {
                    std::cout << "Invalid input!\n";
                    std::cin.clear();
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(),'\n'
                    );
                    break;                    
            }
            account.withdraw(amount);
            break;
            }

            case 4:
                account.saveAccount();
                std::cout << "Account saved!\n";
                std::cout << "Goodbye!\n";
                break;

            default:
                std::cout << "Invalid option!\n";
        }
    }

    return 0;
}
