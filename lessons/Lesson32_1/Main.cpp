#include <iostream>
#include <memory>
#include <cstddef>
#include <stdexcept>

class Request
{
private:
    int m_Id;

public:
    explicit Request(int id)
        : m_Id(id)
    {
        if (id == 1003)
        {
            throw std::runtime_error("Construction failed!");
        }

        std::cout << "Constructed: " << m_Id << '\n';
    }

    ~Request()
    {
        std::cout << "Destroyed: "
            << m_Id << '\n';
    }

    int GetId() const
    {
        return m_Id;
    }
};

int main()
{
    {
        std::allocator<Request> allocator;


        auto* p = allocator.allocate(3);
        std::cout << "Memory allocated!\n";

        for (int i = 0; i < 3; i++)
        { 
            std::construct_at(p+i, 2001+i);
            std::cout << p[i].GetId() << '\n';
        }
        for (int i = 3; i > 0; i--)
        {
            std::destroy_at(p + i-1);
        }

        allocator.deallocate(p, 3);
        std::cout << "Memory released!\n";
    }
    std::cout << '\n';
    {
        using Alloc = std::allocator<Request>;
        using Traits = std::allocator_traits<Alloc>;

        Alloc allocator;

        constexpr std::size_t count = 3;

        auto* p = Traits::allocate(allocator, count);

        std::size_t constructed = 0;

        try
        {
            for (; constructed < count; ++constructed)
            {
                Traits::construct(allocator, p + constructed, 1001 + static_cast<int>(constructed));
            }
        }
        catch (const std::exception& e)
        {
            std::cout << e.what() << '\n';

            for (int i = constructed; i > 0; i--)
            {
                Traits::destroy(allocator, p + i - 1);
            }

            Traits::deallocate(allocator, p, count);
            return 1;
        }

        for (int i = count; i > 0; i--)
        {
            Traits::destroy(allocator, p + i - 1);
        }

        Traits::deallocate(allocator, p, count);
    }

    return 0;
}