#include <iostream>
#include <type_traits>

template<typename T>
class TypeInspector
{
public:
    static void Print()
    {
        std::cout << std::boolalpha;

        std::cout << "Is integral: " << std::is_integral_v<T> << std::endl;

        std::cout << "Is pointer: " << std::is_pointer_v<T> << std::endl;
    }
};

int main()
{
    TypeInspector<int>::Print();
    TypeInspector<double>::Print();
    TypeInspector<int*>::Print();

    return 0;
}
