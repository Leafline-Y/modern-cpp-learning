#include <iostream>
#include <cstring>
#include <cstdint>
#include <cstdio>

using namespace std;

class String
{
    public:
        String() = default;

        String(const char* string)
        {
            printf("Created!\n");

            m_Size = strlen(string);
            m_Data = new char[m_Size+1];

            memcpy(m_Data, string, m_Size+1);
        }
        String(const String& other) 
        {
            printf("Copied!\n");

            m_Size = other.m_Size;
            m_Data = new char[m_Size+1];

            memcpy(m_Data, other.m_Data, m_Size+1);
        }
        String& operator=(const String& other)
        {
            if (this == &other)
                return *this;

            char* newData = nullptr;

            if (other.m_Data != nullptr)
            {
                newData = new char[other.m_Size + 1];
                memcpy(newData, other.m_Data,
                    other.m_Size + 1);
            }

            delete[] m_Data;

            m_Data = newData;
            m_Size = other.m_Size;

            return *this;
        }
        String(String&& other) noexcept
        {
            printf("Moved!\n");

            m_Size = other.m_Size;
            m_Data = other.m_Data;

            other.m_Data = nullptr;
            other.m_Size = 0;
        }
        String& operator=(String&& other) noexcept
        {
            if (this == &other)
                return *this;

            delete[] m_Data;

            m_Data = other.m_Data;
            m_Size = other.m_Size;

            other.m_Data = nullptr;
            other.m_Size = 0;

            return *this;
        }
        ~String()
        {
            printf("Destroyed!\n");
            delete []m_Data;
        }
        void Print()
        {
            for (uint32_t i = 0; i< m_Size; i++)
            {
                printf("%c",m_Data[i]);
            }
            printf("\n");
        }
    private:
        char* m_Data;
        uint32_t m_Size;
};


class Entity
{
public:
    Entity(const String& name)
        : m_Name(name)
    {
    }

    Entity(String&& name)
        : m_Name(std::move(name))
    {
    }

    void PrintName()
    {
        m_Name.Print();
    }

private:
    String m_Name;
};


int main() {
    String name("Leafline");
    Entity entity1(name);
    entity1.PrintName();
    cout << endl;
    Entity entity2(String("Leafline"));
    entity2.PrintName();
    return 0;
}