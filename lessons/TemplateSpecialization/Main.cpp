#include <iostream>
#include <string>

template<typename T>
class Box
{
private:
    T m_Value;

public:
    Box(T value) : m_Value(value) {}

    T GetValue() const
    {
        return m_Value;
    }
};

template<>
class Box<bool>
{
private:
	bool m_Value;
public:
	Box(bool value) : m_Value(value) {}

	bool GetValue() const
	{
		return m_Value;
	}

    void PrintValue() const
    {
		std::cout <<( m_Value ? "Yes" : "No" )<< std::endl;
    }
};

int main()
{
    Box<int> a(100);
    Box<bool> b(true);
    Box<bool> c(false);
    std::cout << a.GetValue() << std::endl;
    std::cout << b.GetValue()<<std::endl;
    b.PrintValue();
    c.PrintValue();
    return 0;
}