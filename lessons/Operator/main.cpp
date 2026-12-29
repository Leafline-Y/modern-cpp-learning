#include <iostream>
#include <stdexcept>
#include <numeric>
using namespace std;

class Fraction {
private:
	int num;
	int den;
	void normalize()
	{
		if (den == 0) throw invalid_argument("denominator is zero");
		if (den < 0) { num = -num; den = -den; }   // 保证分母为正
		int g = gcd(num, den);             // gcd 总是返回非负数
		if (g > 1) { num /= g; den /= g; }            // 约分
	}
public:

	Fraction(int n, int d)
		: num(n), den(d)
	{
		normalize();
	}
	Fraction& operator+=(const Fraction& f) {
		num = num * f.den + f.num * den;
		den = den * f.den;
		normalize();
		return *this;
	}
	Fraction& operator-=(const Fraction& f) {
		num = num * f.den - den * f.num;
		den = den * f.den;
		normalize();
		return *this;
	}
	Fraction& operator*=(const Fraction& f) {
		num *= f.num;
		den *= f.den;
		normalize();
		return *this;
	}
	Fraction& operator/=(const Fraction& f) {
		if (f.num == 0) throw invalid_argument("division by zero");
		num *= f.den;
		den *= f.num;
		normalize();
		return *this;
	}
	Fraction operator-() const {
		return Fraction(-num, den);
	}
	bool operator==(const Fraction& f) const {
		return num == f.num && den == f.den;
	}
	friend ostream& operator<<(ostream& os, const Fraction& f)
	{
		os << f.num;
		if (f.den != 1) os << '/' << f.den;
		return os;
	}
};
Fraction operator+( Fraction a, const Fraction& b){ return a += b; }
Fraction operator-( Fraction a, const Fraction& b){ return a -= b; }
Fraction operator*(Fraction a, const Fraction& b) { return a *= b; }
Fraction operator/(Fraction a, const Fraction& b) { return a /= b; }

int main() 
{
	Fraction a{ 1, 2 }, b{ 3, 4 };

	cout<<a + b << '\n';        // 5/4
	cout<< a - b << '\n';        // -1/4
	cout<< a * b << '\n';        // 3/8
	cout<< a / b << '\n';        // 2/3
	cout<< -a << '\n';           // -1/2
	cout<< Fraction{ 6, -8 } << '\n';  // -3/4
	cout<< Fraction{ 4, 2 } << '\n';   // 2

	cout << (a == Fraction{ 2, 4 }) << '\n'; // true


	a += b;
	cout << a << '\n';            // 5/4

	return 0;
}