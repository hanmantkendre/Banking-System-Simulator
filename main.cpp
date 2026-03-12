#include <bits/stdc++.h>
using namespace std;

class Account {
public:
    int accNo;
    string name;
    string password;
    double balance;

    Account() {}

    Account(int a, string n, string p, double b) {
        accNo = a;
        name = n;
        password = p;
        balance = b;
    }
};

vector<Account> accounts;

void loadAccounts() {
    ifstream file("output/accounts.txt");
    accounts.clear();

    int accNo;
    string name, password;
    double balance;

    while(file >> accNo >> name >> password >> balance) {
        accounts.push_back(Account(accNo, name, password, balance));
    }

    file.close();
    if(!file){
        cout<<"No account file found";
    }
}

void saveAccounts() {
    ofstream file("accounts.txt");

    for(auto &acc : accounts) {
        file << acc.accNo << " "
             << acc.name << " "
             << acc.password << " "
             << acc.balance << endl;
    }

    file.close();
}

void logTransaction(string msg) {
    ofstream file("output/transactions.txt", ios::app);
    file << msg << endl;
    file.close();
}


void createAccount() {

    int accNo;
    string name, password;

    cout << "Enter account number: ";
    cin >> accNo;

    cout << "Enter name: ";
    cin >> name;

    cout << "Enter password: ";
    cin >> password;

    Account newAcc(accNo, name, password, 0);
    accounts.push_back(newAcc);

    saveAccounts();

    cout << "Account created successfully!\n";
}


int login() {

    int accNo;
    string password;

    cout << "Enter account number: ";
    cin >> accNo;

    cout << "Enter password: ";
    cin >> password;

    for(int i = 0; i < accounts.size(); i++) {
        if(accounts[i].accNo == accNo &&
           accounts[i].password == password) {
            return i;
        }
    }

    cout << "Invalid login!\n";
    return -1;
}


void deposit(int index) {

    double amount;

    cout << "Enter amount to deposit: ";
    cin >> amount;

    accounts[index].balance += amount;

    logTransaction("Deposit " + to_string(amount) +
                   " to account " +
                   to_string(accounts[index].accNo));

    saveAccounts();

    cout << "Deposit successful!\n";
}


void withdraw(int index) {

    double amount;

    cout << "Enter amount to withdraw: ";
    cin >> amount;

    if(amount > accounts[index].balance) {
        cout << "Insufficient balance\n";
        return;
    }

    accounts[index].balance -= amount;

    logTransaction("Withdraw " + to_string(amount) +
                   " from account " +
                   to_string(accounts[index].accNo));

    saveAccounts();

    cout << "Withdrawal successful!\n";
}


void transfer(int index) {

    int target;
    double amount;

    cout << "Enter target account number: ";
    cin >> target;

    cout << "Enter amount: ";
    cin >> amount;

    if(amount > accounts[index].balance) {
        cout << "Insufficient balance\n";
        return;
    }

    for(int i = 0; i < accounts.size(); i++) {

        if(accounts[i].accNo == target) {

            accounts[index].balance -= amount;
            accounts[i].balance += amount;

            logTransaction("Transfer " +
                           to_string(amount) +
                           " from " +
                           to_string(accounts[index].accNo) +
                           " to " +
                           to_string(target));

            saveAccounts();

            cout << "Transfer successful!\n";
            return;
        }
    }

    cout << "Target account not found\n";
}


void checkBalance(int index) {

    cout << "Current balance: "
         << accounts[index].balance
         << endl;
}


void showTransactions() {

    ifstream file("transactions.txt");
    string line;

    cout << "\nTransaction History:\n";

    while(getline(file, line)) {
        cout << line << endl;
    }

    file.close();
}

int main() {

    loadAccounts();

    int choice;

    while(true) {

        cout << "\n--- Banking System ---\n";
        cout << "1 Create Account\n";
        cout << "2 Login\n";
        cout << "3 Exit\n";
        cin >> choice;

        if(choice == 1) {
            createAccount();
        }

        else if(choice == 2) {

            int userIndex = login();

            if(userIndex == -1)
                continue;

            int opt;

            while(true) {

                cout << "\n1 Deposit\n";
                cout << "2 Withdraw\n";
                cout << "3 Transfer\n";
                cout << "4 Balance\n";
                cout << "5 Transaction History\n";
                cout << "6 Logout\n";

                cin >> opt;

                if(opt == 1) deposit(userIndex);
                else if(opt == 2) withdraw(userIndex);
                else if(opt == 3) transfer(userIndex);
                else if(opt == 4) checkBalance(userIndex);
                else if(opt == 5) showTransactions();
                else break;
            }
        }

        else if(choice == 3) {
            break;
        }
    }

    return 0;
}