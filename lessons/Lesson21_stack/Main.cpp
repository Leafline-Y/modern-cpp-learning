#include <iostream>
#include <stack>
#include <string>

#include <windows.h>

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    std::stack<std::string> operations;

    // TODO 1：添加四条操作记录
	operations.emplace("操作1");
	operations.emplace("操作2");
	operations.emplace("操作3");
	operations.emplace("操作4");
    // TODO 2：输出当前栈顶操作
    std::cout << "当前栈顶操作: " << operations.top() << std::endl;

    // TODO 3：撤销一次操作
    operations.pop();

    // TODO 4：输出撤销后的栈顶操作
    std::cout << "撤销后的栈顶操作: " << operations.top() << std::endl;

    // TODO 5：输出剩余操作数量
    std::cout << "剩余操作数量: " << operations.size() << std::endl;

    return 0;
}