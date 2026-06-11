#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class BankAccount {
private:
    int accNo;
    string name;
    float balance;

public:
    void createAccount() {
        cout << "Enter Account Number: ";
        cin >> accNo;
        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Initial Deposit: ";
        cin >> balance;
    }

    void displayAccount() {
        cout << "\nAccount Number: " << accNo;
        cout << "\nCustomer Name: " << name;
        cout << "\nBalance: " << balance << endl;
    }

    int getAccNo() {
        return accNo;
    }

    float getBalance() {
        return balance;
    }

    void deposit(float amount) {
        balance += amount;
    }

    void withdraw(float amount) {
        if (amount <= balance)
            balance -= amount;
        else
            cout << "Insufficient Balance!\n";
    }

    void writeToFile() {
        ofstream file("accounts.dat", ios::binary | ios::app);
        file.write((char*)this, sizeof(*this));
        file.close();
    }
};

void displayAllAccounts() {
    BankAccount acc;
    ifstream file("accounts.dat", ios::binary);

    while (file.read((char*)&acc, sizeof(acc))) {
        acc.displayAccount();
        cout << "\n-----------------\n";
    }

    file.close();
}

int main() {
    BankAccount acc;
    int choice;

    do {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====\n";
        cout << "1. Create Account\n";
        cout << "2. Display All Accounts\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            acc.createAccount();
            acc.writeToFile();
            cout << "Account Created Successfully!\n";
            break;

        case 2:
            displayAllAccounts();
            break;

        case 3:
            cout << "Thank You!\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 3);

    return 0;
}
