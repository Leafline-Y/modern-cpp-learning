#include <iostream>
#include <concepts>
#include <string>
template<typename T>
concept HasPrint = requires(T & obj)
{
    // TODO：要求 obj 能够调用 Print()
	obj.Print();
};

class Entity
{
public:
    void Print() const {}
};

template<typename T>
concept HasGetValue = requires(T & obj)
{
    // TODO：检查 GetValue() 是否存在
    // 并要求返回值可以转换为 int
    //{ 表达式 } -> 概念约束;
    { obj.GetValue() } -> std::convertible_to<int>;
};

class Score
{
public:
    int GetValue() const { return 100; }
};

class Label
{
public:
    std::string GetValue() const { return "Hello"; }
};

class Player
{
public:
    void Attack() const {}
};

class Report
{
public:
	void Print() const {
        std::cout << "Printing report" << std::endl;
    }
	int GetValue() const { return 42; }
};

template <typename T>
concept PrintableScore = HasPrint<T> && HasGetValue<T>;

template<typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template<Numeric T>
class Box
{
private:
	T value;
public:
	Box(T val) : value(val) {
        std::cout << value << std::endl;
    }

    T GetValue() const
    {
        return value;
    }
};

template<typename T>
concept GenericData = requires(const T & obj)
{
	{ obj.GetValue() } -> std::convertible_to<int>;
    { obj.Print() };
};

template<GenericData T>
class GenericDataBox
{
private:
	T value;
public:
    GenericDataBox(T val) : value(val) {
	}
    void Print() const {
		std::cout << "Printing GenericDataBox" << std::endl;
		value.Print();
    }
    int GetValue() const { return value.GetValue(); }
};

static_assert(HasPrint<Entity>);
static_assert(HasGetValue<Score>);
static_assert(!HasGetValue<Label>);
static_assert(!HasPrint<Player>);
static_assert(PrintableScore<Report>);
static_assert(!PrintableScore<Entity>);
static_assert(!PrintableScore<Score>);
static_assert(GenericData<Report>);
static_assert(!GenericData<Player>);

int main()
{
    std::cout << "Concept test passed!" << std::endl;
    std::cout << "HasGetValue test passed!" << std::endl;
    Box<int> a(100);
    Box<double> b(3.14);
    

    GenericDataBox<Report> report(Report{});

    std::cout << report.GetValue() << std::endl;

    report.Print();

    std::cout << report.GetValue() << std::endl;
    return 0;
}
