#include <iostream>
#include <string>
using namespace std;


template<typename T,int N>
class Array
{
private:
	T m_Array[N];
public:
	int GetSize() { return N; }
};

template<typename T,typename U>
auto Add(T a, U b)
{
    return a + b;
}

template<typename T>
void Print(T value)
{
    cout << value << endl;
}

int main() {
	Print("Hello, World!");
	Print(42);
	Print(5.20);

	Array<string,5> arr;
	cout << "Size of array: " << arr.GetSize() << endl;

	cout << "Sum of 5 and 10: " << Add(5, 10) << endl;

	return 0;
}