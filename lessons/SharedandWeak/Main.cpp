#include <iostream>
#include <memory>
using namespace std;

class B;

class A
{
public:
    shared_ptr<B> ptr;

    A()
    {
        cout << "A Created!" << endl;
    }

    ~A()
    {
        cout << "A Destroyed!" << endl;
    }
};

class B
{
public:
    weak_ptr<A> ptr;


    void AccessA()
    {
        auto shared = ptr.lock();

        if (shared)
        {
            cout << "A is alive!" << endl;
        }
        else
        {
            cout << "A has been destroyed!" << endl;
        }
    }


    B()
    {
        cout << "B Created!" << endl;
    }

    ~B()
    {
        cout << "B Destroyed!" << endl;
    }
};


class Entity
{
public:
    Entity()
    {
        cout << "Created Entity" << endl;
    }

    ~Entity()
    {
        cout << "Destroyed Entity" << endl;
    }

    void Print()
    {
        cout << "Hello Entity!" << endl;
    }
};

int main()
{
    {
        auto p1 = make_shared<Entity>();

        cout << "A: " << p1.use_count() << endl;

        {
            shared_ptr<Entity> p2 = p1;

            cout << "B: " << p1.use_count() << endl;

            p2->Print();
        }

        cout << "C: " << p1.use_count() << endl;
    }
    
    cout << endl;

    {
        auto p1 = make_shared<Entity>();
        auto p2 = p1;

        cout << p1.use_count() << endl;

        p2.reset();

        cout << p1.use_count() << endl;
        cout << (p2 == nullptr) << endl;

        p1.reset();

        cout << "End" << endl;

    }

    cout << endl;

    {
        auto a = make_shared<A>();
        auto b = make_shared<B>();

        a->ptr = b;//B:2
		b->ptr = a;//A:1

        cout << "A count: " << a.use_count() << endl;
        cout << "B count: " << b.use_count() << endl;
    }

    cout << endl;

    {
        auto p1 = make_shared<Entity>();

        weak_ptr<Entity> wp = p1;

        {
            auto p2 = wp.lock();

            cout << "A: " << p1.use_count() << endl;
        }

        cout << "B: " << p1.use_count() << endl;

        p1.reset();

        cout << "C: " << wp.expired() << endl;
    }

    return 0;
}
