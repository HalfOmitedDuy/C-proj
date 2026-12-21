#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;


class Fraction {
private:
	int num;
	int den;
	// Declear function to find greatest common devisor
	// Note that this method only works when
	// both a and b are non negative
	int gcd(int a, int b) const {
		if (b == 0) return a;
		return gcd(b, a % b);
	}

	void simplify() {
		// Move negative sign to numerator
		if (den < 0) {
			num = -num;
			den = -den;
		}
		//Enforce non- negative to find GCD
		int common = gcd(abs(num),abs(den));
		if (common > 0) {
			num /= common;
			den /= common;
		}
	}
public:
	Fraction(int n = 0, int d = 1) : num(n), den(d) {
		if (den == 0) {
			den = 1; // Zero denominator becomes 1
		}
		simplify();
	}
	int getNum() const {
		return num;
	};
	int getDen() const {
		return den;
	};
	Fraction operator+(const Fraction &o) const {
		return Fraction(num * o.den + o.num * den, den * o.den);
	};
	bool operator==(const Fraction &o) {
		return num == o.num && den == o.den;
	};

	friend ostream& operator<<(ostream &out, const Fraction &f);
};

// This is the same as how we print the first 2 operation
// Just that due to cout << a is std::ostream, a class we didn’t write
// so we can’t add a member function to it.
// You need to define operator<< as a non-member function,
// and to let it read the private num and den, then  declare it a friend inside Fraction
ostream& operator<<(ostream &out, const Fraction &f) {
	out << f.num << "/" << f.den;
	return out;
}

int main() {
	Fraction a(4, 0);
	Fraction b(6, -12);
	cout << a.getNum() << "/" << a.getDen() << endl;
	cout << b.getNum() << "/" << b.getDen() << endl;
	Fraction c = a + b;
	cout << c.getNum() << "/" << c.getDen() << endl;
	Fraction d (-1,2);
	// The parenthesis is needed due to order of operation
	cout << (b == d) << endl;

	cout << a;
	// the standard library defines operator<< for those int, str, bool, ....
	// It has never heard of Fraction, so when it sees cout << a,
	// it has no rule for that combination and reports “no match for operator<<.”

	return 0;
};
