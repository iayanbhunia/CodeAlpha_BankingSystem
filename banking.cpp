#include <iostream>
#include <vector>
using namespace std;

class Transaction {

public:
    string type;
    double amount;

    Transaction(string t, double a) {
        type = t;
        amount = a;
    }
};

class Account {

private:
    int accountNumber;
    string customerName;
    double balance;

    vector<Transaction> history;

public:

    Account(int accNo, string name, double bal) {

        accountNumber = accNo;
        customerName = name;
        balance = bal;
    }

    void deposit(double amount) {

        balance += amount;

        history.push_back(
            Transaction("Deposit", amount));

        cout << "Deposit Successful!\n";
    }

    void withdraw(double amount) {

        if(amount > balance) {

            cout << "Insufficient Balance!\n";
            return;
        }

        balance -= amount;

        history.push_back(
            Transaction("Withdraw", amount));

        cout << "Withdrawal Successful!\n";
    }

    void transfer(Account &receiver, double amount) {

        if(amount > balance) {

            cout << "Insufficient Balance!\n";
            return;
        }

        balance -= amount;
        receiver.balance += amount;

        history.push_back(
            Transaction("Transfer Sent", amount));

        receiver.history.push_back(
            Transaction(
                "Transfer Received",
                amount));

        cout << "Transfer Successful!\n";
    }

    void showBalance() {

        cout << "Current Balance: "
             << balance << endl;
    }

    void showTransactions() {

        cout << "\nTransaction History:\n";

        for(auto t : history) {

            cout << t.type
                 << " : "
                 << t.amount
                 << endl;
        }
    }
};

int main() {

    int accNo1, accNo2;
    string name1, name2;

    double balance1, balance2;

    cout << "Enter Account 1 Number: ";
    cin >> accNo1;

    cout << "Enter Account 1 Holder Name: ";
    cin >> name1;

    cout << "Enter Initial Balance: ";
    cin >> balance1;

    cout << "\nEnter Account 2 Number: ";
    cin >> accNo2;

    cout << "Enter Account 2 Holder Name: ";
    cin >> name2;

    cout << "Enter Initial Balance: ";
    cin >> balance2;

    Account acc1(accNo1, name1, balance1);
    Account acc2(accNo2, name2, balance2);

    double depositAmount;
    double withdrawAmount;
    double transferAmount;

    cout << "\nEnter Deposit Amount: ";
    cin >> depositAmount;

    acc1.deposit(depositAmount);

    cout << "Enter Withdraw Amount: ";
    cin >> withdrawAmount;

    acc1.withdraw(withdrawAmount);

    cout << "Enter Transfer Amount: ";
    cin >> transferAmount;

    acc1.transfer(acc2, transferAmount);

    cout << "\n===== Account 1 Details =====\n";

    acc1.showBalance();
    acc1.showTransactions();

    cout << "\n===== Account 2 Details =====\n";

    acc2.showBalance();
    acc2.showTransactions();

    return 0;
}