#include <iostream>
#include <memory>
#include <utility>
#include <string>
#include <vector>

class MyString
{
private:
	std::string m_str;
public:
    MyString(const std::string& str)
    {
        m_str = str;
        std::cout << "Copy constructor:"  << std::endl;
    }

    MyString(std::string&& str)
    {
		m_str = std::move(str);
        std::cout << "Move constructor:"  << std::endl;
    }

	void Print() const
	{
		std::cout << m_str << std::endl;
	}   
};

template<typename T, typename... Args>
std::unique_ptr<T> Create(Args&&... args)
{
    // TODO 1：使用 new 创建 T 类型对象
    // TODO 2：将创建的对象交给 unique_ptr 管理
    // TODO 3：返回 unique_ptr
    std::unique_ptr<T> ptr(new T(std::forward<Args>(args)...));
    return ptr;
}

int main()
{
    // 后续测试
    auto str = Create<std::string>("Hello C++");
    std::cout << *str << std::endl;

    auto v = Create<std::vector<int>>(10, 100);
    std::cout << v->size() << std::endl;
    std::cout << v->front() << std::endl;
    std::cout << v->back() << std::endl;

    std::string st = "Hello";

    auto a = Create<MyString>(st);
	a->Print();
    auto b = Create<MyString>(std::move(st));
	b->Print();

    st = "Reused";
    std::cout << st << std::endl;

    return 0;
}
