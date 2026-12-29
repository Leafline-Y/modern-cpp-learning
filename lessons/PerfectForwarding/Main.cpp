#include <iostream>
#include <utility>
#include <string>

void Process(int& value)
{
	std::cout << "Lvalue reference: " << value << std::endl;
}

void Process(int&& value)
{
	std::cout << "Rvalue reference: " << value << std::endl;
}	

template <typename T>
void Forward(T&& value)
{
	Process(std::forward<T>(value));
}

void Target(int& a, int&& b, std::string&& c)
{
	std::cout << "First: " << a << std::endl;
	std::cout << "Second: " << b << std::endl;
	std::cout << "Third: " << c << std::endl;
}

template<typename...Args>
void ForwardAll(Args&&...args)
{
	Target(std::forward<Args>(args)...);
}
int main()
{
	int a = 10;
	Forward(a);
	Forward(20);
	Forward(std::move(a));
	ForwardAll(a, 20, std::string("Hello C++"));
	return 0;
}