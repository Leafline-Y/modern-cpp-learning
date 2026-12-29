#include <iostream>
#include <string>

using namespace std;

template<typename T>
class Box
{
private:
    T m_Value;

public:

    // 第一步：实现构造函数
	Box(T value) : m_Value(value) {}

    // 第二步：实现 GetValue() 成员函数
    T GetValue() const { return m_Value; }

};

template<typename T, typename U>
class Pair
{
private:
    T m_First;
    U m_Second;

public:

    // 第一步：实现构造函数
	Pair(T first, U second) : m_First(first), m_Second(second) {}
    // 第二步：实现 GetFirst()
    T GetFirst() const { return m_First; }
    // 第三步：实现 GetSecond()
	U GetSecond() const { return m_Second; }
};


int main()
{
    Box<int> a(100);
    Box<double> b(3.14);
    Box<string> c("Leafline");

    cout << a.GetValue() << endl;
    cout << b.GetValue() << endl;
    cout << c.GetValue() << endl;

    const Box<int> d(999);
    cout << d.GetValue() << endl;
    
    Pair<string, int> student("Leafline", 18);
    cout << student.GetFirst() << endl;
    cout << student.GetSecond() << endl;

    return 0;
}