#include <iostream>
#include <memory>
using namespace std;

class Entity {
public:
    Entity() {
        cout << "Created Entity" << endl;
    }

    ~Entity() {
        cout << "Destroyed Entity" << endl;
    }

    void Print1() {
        cout << "Hello Entity!" << endl;
    }

    void Print2() {
        cout << "Hi Entity!" << endl;
    }

};

int main() {
	//unique_ptr and reset() method
    {
        auto entity = make_unique<Entity>();

        entity->Print1();

		entity.reset();

        if (entity != nullptr)
        {
            entity->Print2();
        }
    }
    cout << endl;
	//unique_ptr and get() method
    {
        auto entity = make_unique<Entity>();

        Entity* p = entity.get();

        p->Print1();

        cout << (entity != nullptr) << endl;


    }
    cout << endl;
	//unique_ptr and release() method
    {
        auto entity = make_unique<Entity>();

        Entity* p = entity.release();

        cout << (entity == nullptr) << endl;

        p->Print1();

        delete p;
    }

    return 0;
}