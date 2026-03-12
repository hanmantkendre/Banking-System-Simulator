# Banking-System-Simulator

A simple **command‑line banking system simulator** written in C++. It allows users to create accounts, log in, deposit, withdraw, transfer money, view their balance and transaction history. Data is persisted between runs using plain text files.

---

##  Features

* Create a new account with an account number, name and password
* Login authentication
* Deposit and withdraw funds
* Transfer money between accounts
* Check current balance
* View all past transactions
* Transactions are logged to a file for auditing

##  Requirements

* A C++ compiler supporting C++11 or later (e.g. `g++`, `clang++`)
* A Unix‑like environment (Linux, macOS, WSL)

##  Building the Project

1. Open a terminal in the project root (`/workspaces/Banking-System-Simulator`).
2. Compile the source with your compiler:

```bash
# simple build using g++
g++ main.cpp -o banking -std=c++11
```

This will produce an executable named `banking`.

##  Running the Simulator

```bash
# make sure the output directory exists (created automatically by the program in some operations)
mkdir -p output

# start the program
./banking
```

The program will prompt you for actions through a text menu.

> **Note:**
> * `loadAccounts()` reads from `output/accounts.txt`.
> * `saveAccounts()` writes to `accounts.txt` in the current directory.
> * `transactions.txt` is used for transaction history; an `output/` subdirectory is created when logging.

Files are simple space‑separated lists. Example line in `accounts.txt`:

```
12345 Alice p@ssw0rd 2500.00
```

##  File Structure

```
accounts.txt       # persistent account database
main.cpp           # application source code
transactions.txt   # transaction log
output/            # folder used for account loading and log append
```

##  Contributing

Feel free to fork this repository and add features such as:

* Improved password handling / hashing
* A menu-driven shell script wrapper
* A GUI front end

##  License

This project is provided "as-is" without warranty. Use freely for learning and experimentation.
