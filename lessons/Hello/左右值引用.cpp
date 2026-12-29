#include <iostream>
using namespace std;

int main()
{
    int a = 10;

    // 1. 创建一个左值引用
    int& b = a;

    // 2. 创建一个右值引用
    int&& c = 10;

    // 3. 修改左值引用，观察 a 的变化
    b = 20;
    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "c = " << c << endl;
    return 0;
}
