#include <iostream>
#include <concepts>
#include <type_traits>
/*template<std::integral T>
void Print(T value)
{
	std::cout << "Integral value: " << value << std::endl;
}

template<typename T>
requires std::floating_point<T>
void Print(T value)
{
	std::cout << "Floating-point value: " << value << std::endl;
}
*/
template<typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template<Numeric T>
void Print(T value)
{
	std::cout << "Numeric value: " << value << std::endl;
}

int main()
{
	Print(42);
	Print(3.14);
	Print(short(20));
	Print(2.5f);
	Print('A');
	Print(true);
	Print(100);
	Print(3.14);
	Print(2.5f);
	Print(true);
	return 0;
}