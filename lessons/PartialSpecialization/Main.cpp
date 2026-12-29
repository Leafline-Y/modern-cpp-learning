#include <iostream>
#include <string>

template<typename T, typename U>
class Pair
{
private:
	T m_first;
	U m_second;
public:
	Pair(T first, U second)
		: m_first(first), m_second(second)
	{
	}
	T Getfirst() const { return m_first; }
	U Getsecond() const { return m_second; }
	void Print() const
	{
		std::cout << "Primary Template: " << m_first << " " << m_second << std::endl;
	}

};

template<typename T>
class Pair<T, int>
{
private:
	T m_first;
	int m_second;
public:
	Pair(T m_first, int m_second)
		: m_first(m_first), m_second(m_second)
	{
	}
	T Getfirst() const { return m_first; }
	int Getsecond() const { return m_second; }
	void Print() const
	{
		std::cout << "PartialSpecialization: " << m_first << " " << m_second << std::endl;
	}
};

template<typename T>
class Pair<T, T>
{
private:
	T m_first;
	T m_second;
public:
	Pair(T m_first, T m_second)
		: m_first(m_first), m_second(m_second)
	{
	}
	T Getfirst() const { return m_first; }
	T Getsecond() const { return m_second; }
	void Print() const
	{
		std::cout << "OneType PartialSpecialization: " << m_first << " " << m_second << std::endl;
	}
};

template<>
class Pair<int, int>
{
private:
	int m_first;
	int m_second;
public:
	Pair(int m_first, int m_second)
		: m_first(m_first), m_second(m_second)
	{
	}
	int Getfirst() const { return m_first; }
	int Getsecond() const { return m_second; }
	void Print() const
	{
		std::cout << "FullSpecialization: " << m_first << " " << m_second << std::endl;
	}
};


int main()
{ 
	Pair<std::string, int> a("Leafline", 18);
	Pair<double, int> b(3.14, 100);
	Pair<std::string, double> c("C++", 20.5);
	Pair<int, int> d(10, 20);
	Pair<std::string, std::string> e("Hello", "World");
	a.Print();
	b.Print();
	c.Print();
	d.Print();
	e.Print();
	return 0;
}