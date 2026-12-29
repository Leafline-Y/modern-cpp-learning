#include <iostream>
using namespace std;

class Animal 
{
public:
	virtual void speak() = 0;
	virtual void sleep()
	{
		cout << "Animal Sleep " << endl;
	}
};

class Dog : public Animal
{
public:

	void speak() override
	{
		cout << "Dog is barking!" << endl;
	}

	void  sleep() override
	{
		cout << "Dog is sleeping" << endl;
	}

};

class Cat : public Animal
{
public:

	void speak() override
	{
		cout << "Cat is meowing!" << endl;
	}

	void  sleep() override
	{
		cout << "Cat is sleeping" << endl;
	}

};
int main()
{
	Cat cat;
	Dog dog;
	dog.sleep();
	dog.speak();
	cat.sleep();
	cat.speak();
	return 0;
}