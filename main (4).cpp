/******************************************************************************

Welcome to GDB Online.
  GDB online is an online compiler and debugger tool for C, C++, Python, PHP, Ruby, 
  C#, OCaml, VB, Perl, Swift, Prolog, Javascript, Pascal, COBOL, HTML, CSS, JS
  Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Transaction
{
public:
    string type;
    double amount;

    Transaction(string t, double a)
    {
        type = t;
        amount = a;
    }
};

class Account
{
private:
    int accountNumber;
    double balance;
    vector<Transaction> transactions;

public:
    Account(int accNo)
    {
        accountNumber = accNo;
        balance = 0;
    }

    int getAccountNumber()
    {
        return accountNumber;
    }

    double getBalance()
    {
        return balance;
    }

    void deposit(double amount)
    {
        balance += amount;
        transactions.push_back(Transaction("Deposit", amount));

        cout << "Amount Deposited Successfully!" << endl;
    }

    void withdraw(double amount)
    {
        if (amount > balance)
        {
            cout << "Insufficient Balance!" << endl;
        }
        else
        {
            balance -= amount;
            transactions.push_back(Transaction("Withdrawal", amount));

            cout << "Amount Withdrawn Successfully!" << endl;
        }
    }

    void transfer(Account &receiver, double amount)
    {
        if (amount > balance)
        {
            cout << "Insufficient Balance for Transfer!" << endl;
        }
        else
        {
            balance -= amount;
            receiver.balance += amount;

            transactions.push_back(Transaction("Transfer Sent", amount));
            receiver.transactions.push_back(Transaction("Transfer Received", amount));

            cout << "Transfer Successful!" << endl;
        }
    }

    void showTransactions()
    {
        cout << "\nTransaction History:\n";

        if (transactions.empty())
        {
            cout << "No Transactions Found.\n";
            return;
        }

        for (int i = 0; i < transactions.size(); i++)
        {
            cout << i + 1 << ". "
                 << transactions[i].type
                 << " - Rs. "
                 << transactions[i].amount << endl;
        }
    }

    void showAccountInfo()
    {
        cout << "\nAccount Number : " << accountNumber << endl;
        cout << "Current Balance : Rs. " << balance << endl;
    }
};

class Customer
{
private:
    string name;
    int customerID;

public:
    Account account;

    Customer(string n, int id, int accNo)
        : account(accNo)
    {
        name = n;
        customerID = id;
    }

    void displayCustomer()
    {
        cout << "\nCustomer Name : " << name << endl;
        cout << "Customer ID   : " << customerID << endl;

        account.showAccountInfo();
    }
};

int main()
{
    Customer customer1("Rahul", 101, 1001);
    Customer customer2("Priya", 102, 1002);

    int choice;
    double amount;

    do
    {
        cout << "\n===== BANKING SYSTEM =====\n";
        cout << "1. Deposit\n";
        cout << "2. Withdraw\n";
        cout << "3. Transfer Funds\n";
        cout << "4. View Account Information\n";
        cout << "5. View Transaction History\n";
        cout << "0. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter Deposit Amount: ";
            cin >> amount;
            customer1.account.deposit(amount);
            break;

        case 2:
            cout << "Enter Withdrawal Amount: ";
            cin >> amount;
            customer1.account.withdraw(amount);
            break;

        case 3:
            cout << "Enter Transfer Amount: ";
            cin >> amount;
            customer1.account.transfer(customer2.account, amount);
            break;

        case 4:
            customer1.displayCustomer();
            break;

        case 5:
            customer1.account.showTransactions();
            break;

        case 0:
            cout << "Thank You for Using Banking System!" << endl;
            break;

        default:
            cout << "Invalid Choice!" << endl;
        }

    } while (choice != 0);

    return 0;
}