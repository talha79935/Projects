#include <iostream>
#include <string>
using namespace std;

struct BankAccount {
    int accountNumber;
    string holderName;
    int pin;
    double balance;
};

const int SIZE = 3;
BankAccount accounts[SIZE];

// Function to initialize sample accounts
void initializeAccounts() {
    accounts[0] = {1001, "Ali", 1234, 5000};
    accounts[1] = {1002, "Fatima", 2345, 3000};
    accounts[2] = {1003, "Ahmed", 3456, 10000};
}

// Function to find account by number and PIN
int findAccount(int accNo, int pin) {
    for (int i = 0; i < SIZE; i++) {
        if (accounts[i].accountNumber == accNo && accounts[i].pin == pin)
            return i;
    }
    return -1;
}

void withdraw(int index) {
    double amount;
    cout << "Enter amount to withdraw: ";
    cin >> amount;
    if (amount > accounts[index].balance)
        cout << "Insufficient balance!\n";
    else {
        accounts[index].balance -= amount;
        cout << "Withdrawal successful.\n";
    }
}

void deposit(int index) {
    double amount;
    cout << "Enter amount to deposit: ";
    cin >> amount;
    accounts[index].balance += amount;
    cout << "Deposit successful.\n";
}

void checkBalance(int index) {
    cout << "Current Balance: Rs. " << accounts[index].balance << endl;
}

void saveAccounts() {
    cout << "Accounts saved (simulated).\n"; // In real case, you can write to a file
}

void displayAllAccounts() {
    cout << "All Accounts Info:\n";
    for (int i = 0; i < SIZE; i++) {
        cout << "Account Number: " << accounts[i].accountNumber << endl;
        cout << "Holder Name: " << accounts[i].holderName << endl;
        cout << "Balance: Rs. " << accounts[i].balance << endl;
        cout << "------------------------\n";
    }
}

int main() {
    initializeAccounts();
    int choice, accNo, pin, index;

    do {
        cout << "\n--- BANK MENU ---\n";
        cout << "1. Withdraw Cash\n2. Deposit Cash\n3. Check Balance\n";
        cout << "4. Save Accounts\n5. Display All Accounts\n6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice >= 1 && choice <= 3) {
            cout << "Enter Account Number: ";
            cin >> accNo;
            cout << "Enter PIN: ";
            cin >> pin;

            index = findAccount(accNo, pin);
            if (index == -1) {
                cout << "Invalid account or PIN.\n";
                continue;
            }
        }

        switch (choice) {
            case 1: withdraw(index); break;
            case 2: deposit(index); break;
            case 3: checkBalance(index); break;
            case 4: saveAccounts(); break;
            case 5: displayAllAccounts(); break;
            case 6: cout << "Thank you. Exiting...\n"; break;
            default: cout << "Invalid choice.\n";
        }

    } while (choice != 6);

    return 0;
}







