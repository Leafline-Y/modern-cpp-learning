#include <iostream>
#include <string>
template <typename... Args>
void Print(Args... args) {
	(std::cout << ... << args )<< std::endl;
	//函数参数包展开
	std::cout << "Number of arguments: " << sizeof...(args) << std::endl;
	//模板参数包展开
	std::cout << "Number of parameter types: " << sizeof...(Args) << std::endl;
}

// TODO 1：递归终止函数
void PrintRecursive()
{

}

// TODO 2：递归处理函数
template<typename T, typename... Args>
void PrintRecursive(T first, Args... rest)
{
	// 1. 打印 first
	std::cout << first;
	// 2. 递归处理 rest
	PrintRecursive(rest...);
}

template <typename ...Args>
auto Sum(Args...args) {
	return (0+...+args);
}
// TODO 3：一元左折叠减法
template<typename... Args>
auto LeftSub(Args... args)
{
	return (... - args);
}
// TODO 4：一元右折叠减法
template<typename... Args>
auto RightSub(Args... args)
{
	return (args - ...);
}
//一元空折叠三种特殊规则：
// && args... -> true if all args are true, false otherwise
// || args... -> true if any args is true, false otherwise
// ,  -> void()

// TODO：定义 Printable Concept
template<typename T>
concept Printable = requires(std::ostream & os, const T & value)
{
	os << value;
};

class NotPrintable {};

template<Printable ...Args>
void PrintConcept(Args... args) {
	(std::cout << ... << args) << std::endl;
}
//另一种写法：
// template<typename ...Args>
// requires (Printable<Args> && ...)
// void PrintConcept(Args... args) {
//   (std::cout << ... << args) << std::endl;
// }
// 编译期测试
static_assert(Printable<int>);
static_assert(Printable<std::string>);
static_assert(!Printable<NotPrintable>);

int main() {
	Print("Hello, ", "World!", " How are you?");
	PrintRecursive("Hello, ", "World!", " How are you?");
	PrintRecursive(10, 3.14, "Hello", 'A', true);
	std::cout << Sum(10, 20) << std::endl;
	std::cout << Sum(10, 20, 30) << std::endl;
	std::cout << Sum(1, 2, 3, 4, 5) << std::endl;
	std::cout << Sum(1.5, 2.5) << std::endl;
	std::cout << Sum(10, 2.5) << std::endl;
	std::cout << Sum() << std::endl;
	std::cout << "LeftSub: "<< LeftSub(20, 5, 2) << std::endl;

	std::cout << "RightSub: "<< RightSub(20, 5, 2) << std::endl;

	PrintConcept("Hello, ", "World!", " How are you?",520,3,14);
	PrintConcept();
	return 0;
}