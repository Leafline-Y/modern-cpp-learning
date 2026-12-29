//当编译器尝试实例化函数模板时，
//如果模板参数替换失败，编译器可以直接将这个候选函数从重载候选集中移除
//而不是立即报错
//这种行为被称为 SFINAE（Substitution Failure Is Not An Error）
#include <iostream>
#include <type_traits>

template <typename T,std::enable_if_t<std::is_integral_v<T>,int> =0 >
void Print(T value)
{
	std::cout << "Integral: " << value << std::endl;
}
template <typename T, std::enable_if_t<std::is_floating_point_v<T>, long> = 0 >
void Print(T value)
{
	std::cout << "Floating point: " << value << std::endl;
}


int main()
{
	Print(100);
	Print(short(20));
	Print(3.14);
	Print(2.5f);
	Print('A');
	Print(true);

	return 0;
}