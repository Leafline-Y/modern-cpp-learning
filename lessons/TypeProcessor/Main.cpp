#include <iostream>
#include <type_traits>
#include <string>

template <typename T>
void Process(T value)
{
	if constexpr (std::is_integral_v<T>)
	{
		std::cout << "Processing integral value: " << value << std::endl;
	}
	else if constexpr (std::is_floating_point_v<T>)
	{
		std::cout << "Processing floating-point value: " << value << std::endl;
	}
	else if constexpr (std::is_pointer_v<T>)
	{
		std::cout << "Processing pointer value: " << value << std::endl;
	}
	else
	{
		std::cout << "Processing unknown type." << std::endl;
	}
}

int main()
{
	int intValue = 42;
	double doubleValue = 3.14;
	std::string strValue = "Hello, World!";
	int* ptrValue = &intValue;
	Process(intValue);      // Integral type
	Process(doubleValue);   // Floating-point type
	Process(strValue);      // Unknown type
	Process(ptrValue);      // Pointer type
	return 0;
}