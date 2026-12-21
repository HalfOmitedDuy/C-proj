#include <iostream>
#include <string>
using namespace std;

class BankAccount {
private:
	string owner;
	double balance;
	static int count;
public:
	BankAccount(string o, double initial) : owner(o), balance(initial < 0 ? 0 : initial) {
		count++;
	};
	bool deposit(double amount) {
		if (amount<=0) return false;
		balance+=amount;
		return true;
	};
	double getBalance() const {
		return balance;
	}
	string getOwner() const {
		return owner;
	}
	static int getCount() {
		return count;
	}
	bool withdraw(double amount);
};


bool BankAccount::withdraw(double amount) {
	if (amount<=0 or amount>balance) return false;
	balance-=amount;
	return true;
}

int BankAccount::count = 0;

int main() {
	BankAccount a("Lan", 100);
	cout << a.deposit(50) << " " << a.withdraw(1000) << " "
	     << a.withdraw(30) << " " << a.getBalance() << endl;   // expected: 1 0 1 120
	BankAccount b("Minh", -20);
	cout << b.getBalance() << " " << BankAccount::getCount() << endl;  // expected: 0 2
	//a.balance = -5000
	return 0;

	BankAccount accounts[] = { BankAccount("An", 10), BankAccount("Binh", 20) };
	for (const BankAccount &acc : accounts) {
		cout << acc.getOwner() << endl;
	}; //Why const and &? (Snippet D answers the const part.)
}