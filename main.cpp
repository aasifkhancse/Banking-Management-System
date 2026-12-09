#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstdio>
using namespace std;

class Bank {
private:
	int accountNumber;
	string name;
	string accountType;
	double balance;

public:

	// Create Account
	void createAccount() {
		cout << "\nEnter Account Number: ";
		cin >> accountNumber;

		// Check duplicate account number
		ifstream check("accounts.txt");

		int acc;
		string n, type;
		double bal;

		while (check >> acc) {
			check.ignore();
			getline(check, n, '|');
			getline(check, type, '|');
			check >> bal;

			if (acc == accountNumber) {
				cout << "Account Already Exists!\n";
				check.close();
				return;
			}
		}
		check.close();

		cin.ignore();

		cout << "Enter Customer Name: ";
		getline(cin, name);

		cout << "Enter Account Type: ";
		getline(cin, accountType);

		cout << "Enter Initial Balance: ";
		cin >> balance;

		if (balance < 0) {
			cout << "Invalid Balance!\n";
			return;
		}

		ofstream file("accounts.txt", ios::app);

		file << accountNumber << "|"
		     << name << "|"
		     << accountType << "|"
		     << fixed << setprecision(2)
		     << balance << endl;

		file.close();

		cout << "\nAccount Created Successfully!\n";
	}

	// Display All Accounts
	void displayAccounts() {
		ifstream file("accounts.txt");

		if (!file) {
			cout << "\nNo Account Records Found!\n";
			return;
		}

		cout << "\n===== ALL BANK ACCOUNTS =====\n";

		bool found = false;

		while (file >> accountNumber) {
			file.ignore();
			getline(file, name, '|');
			getline(file, accountType, '|');
			file >> balance;

			cout << "\nAccount Number: " << accountNumber;
			cout << "\nCustomer Name: " << name;
			cout << "\nAccount Type: " << accountType;
			cout << "\nBalance: Rs. " << fixed
			     << setprecision(2) << balance << endl;

			found = true;
		}

		if (!found)
			cout << "No Accounts Available!\n";

		file.close();
	}

	// Search Account
	void searchAccount() {
		int searchNumber;
		bool found = false;

		cout << "\nEnter Account Number: ";
		cin >> searchNumber;

		ifstream file("accounts.txt");

		while (file >> accountNumber) {
			file.ignore();
			getline(file, name, '|');
			getline(file, accountType, '|');
			file >> balance;

			if (accountNumber == searchNumber) {
				cout << "\nAccount Found!\n";
				cout << "Account Number: " << accountNumber << endl;
				cout << "Customer Name: " << name << endl;
				cout << "Account Type: " << accountType << endl;
				cout << "Balance: Rs. " << balance << endl;

				found = true;
				break;
			}
		}

		file.close();

		if (!found)
			cout << "\nAccount Not Found!\n";
	}

	// Deposit Money
	void depositMoney() {
		int searchNumber;
		double amount;
		bool found = false;

		cout << "\nEnter Account Number: ";
		cin >> searchNumber;

		cout << "Enter Deposit Amount: ";
		cin >> amount;

		if (amount <= 0) {
			cout << "Invalid Amount!\n";
			return;
		}

		ifstream file("accounts.txt");
		ofstream temp("temp.txt");

		while (file >> accountNumber) {
			file.ignore();
			getline(file, name, '|');
			getline(file, accountType, '|');
			file >> balance;

			if (accountNumber == searchNumber) {
				balance += amount;
				found = true;
			}

			temp << accountNumber << "|"
			     << name << "|"
			     << accountType << "|"
			     << balance << endl;
		}

		file.close();
		temp.close();

		if (found) {
			remove("accounts.txt");
			rename("temp.txt", "accounts.txt");
			cout << "\nMoney Deposited Successfully!\n";
		} else {
			remove("temp.txt");
			cout << "\nAccount Not Found!\n";
		}
	}

	// Withdraw Money
	void withdrawMoney() {
		int searchNumber;
		double amount;
		bool found = false;
		bool success = false;

		cout << "\nEnter Account Number: ";
		cin >> searchNumber;

		cout << "Enter Withdraw Amount: ";
		cin >> amount;

		if (amount <= 0) {
			cout << "Invalid Amount!\n";
			return;
		}

		ifstream file("accounts.txt");
		ofstream temp("temp.txt");

		while (file >> accountNumber) {
			file.ignore();
			getline(file, name, '|');
			getline(file, accountType, '|');
			file >> balance;

			if (accountNumber == searchNumber) {
				found = true;

				if (balance >= amount) {
					balance -= amount;
					success = true;
				} else {
					cout << "\nInsufficient Balance!\n";
				}
			}

			temp << accountNumber << "|"
			     << name << "|"
			     << accountType << "|"
			     << balance << endl;
		}

		file.close();
		temp.close();

		if (found) {
			remove("accounts.txt");
			rename("temp.txt", "accounts.txt");

			if (success)
				cout << "\nWithdrawal Successful!\n";
		} else {
			remove("temp.txt");
			cout << "\nAccount Not Found!\n";
		}
	}

	// Check Balance
	void checkBalance() {
		int searchNumber;
		bool found = false;

		cout << "\nEnter Account Number: ";
		cin >> searchNumber;

		ifstream file("accounts.txt");

		while (file >> accountNumber) {
			file.ignore();
			getline(file, name, '|');
			getline(file, accountType, '|');
			file >> balance;

			if (accountNumber == searchNumber) {
				cout << "\nAccount Number: " << accountNumber;
				cout << "\nCustomer Name: " << name;
				cout << "\nAvailable Balance: Rs. "
				     << fixed << setprecision(2)
				     << balance << endl;

				found = true;
				break;
			}
		}

		file.close();

		if (!found)
			cout << "\nAccount Not Found!\n";
	}

	// Close Account
	void closeAccount() {
		int searchNumber;
		bool found = false;
		bool closed = false;

		cout << "\nEnter Account Number to Close: ";
		cin >> searchNumber;

		ifstream file("accounts.txt");

		if (!file) {
			cout << "\nNo Account Records Found!\n";
			return;
		}

		ofstream temp("temp.txt");

		while (file >> accountNumber) {
			file.ignore();
			getline(file, name, '|');
			getline(file, accountType, '|');
			file >> balance;

			if (accountNumber == searchNumber) {
				found = true;

				cout << "\nAccount Found!";
				cout << "\nCustomer Name: " << name;
				cout << "\nCurrent Balance: Rs. "
				     << balance << endl;

				if (balance == 0) {
					closed = true;
					cout << "\nAccount Closed Successfully!\n";
					continue;
				} else {
					cout << "\nCannot Close Account!";
					cout << "\nPlease Withdraw Remaining Balance.\n";
				}
			}

			temp << accountNumber << "|"
			     << name << "|"
			     << accountType << "|"
			     << balance << endl;
		}

		file.close();
		temp.close();

		if (remove("accounts.txt") != 0) {
			cout << "\nError updating account file!\n";
			return;
		}

		if (rename("temp.txt", "accounts.txt") != 0) {
			cout << "\nError saving account records!\n";
			return;
		}

		if (!found)
			cout << "\nAccount Not Found!\n";
	}
};

// Main Function
int main() {
	Bank b;
	int choice;

	do {
		cout << "\n\n";
		cout << "====================================\n";
		cout << "      BANKING MANAGEMENT SYSTEM     \n";
		cout << "====================================\n";

		cout << "1. Create Account\n";
		cout << "2. Display All Accounts\n";
		cout << "3. Search Account\n";
		cout << "4. Deposit Money\n";
		cout << "5. Withdraw Money\n";
		cout << "6. Check Balance\n";
		cout << "7. Close Account\n";
		cout << "8. Exit\n";

		cout << "====================================\n";
		cout << "Enter Your Choice: ";
		cin >> choice;

		switch (choice) {

		case 1:
			b.createAccount();
			break;

		case 2:
			b.displayAccounts();
			break;

		case 3:
			b.searchAccount();
			break;

		case 4:
			b.depositMoney();
			break;

		case 5:
			b.withdrawMoney();
			break;

		case 6:
			b.checkBalance();
			break;

		case 7:
			b.closeAccount();
			break;

		case 8:
			cout << "\nThank You For Using Our Bank!\n";
			break;

		default:
			cout << "\nInvalid Choice! Try Again.\n";
		}

	} while (choice != 8);

	return 0;
}
