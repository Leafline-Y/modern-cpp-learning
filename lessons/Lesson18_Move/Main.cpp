#include <iostream>
#include <string>
#include <utility>
#include<vector>
class Student
{
private:
    std::string m_Name;

public:
    Student(std::string name)
        : m_Name(std::move(name))
    {
        std::cout << "Student Constructor: "
            << m_Name << std::endl;
    }

    Student(const Student& other)
        : m_Name(other.m_Name)
    {
        std::cout << "Copy Constructor: "
            << m_Name << std::endl;
    }

    Student(Student&& other) noexcept
        : m_Name(std::move(other.m_Name))
    {
        std::cout << "Move Constructor: "
            << m_Name << std::endl;
    }
};

int main()
{
    std::vector<Student> students;

    students.reserve(2);

    while (students.size() < students.capacity())
    {
        students.emplace_back(
            std::to_string(students.size())
        );
    }
    std::cout << "===== Reallocation ====="
        << std::endl;
    students.emplace_back("New Student");

    return 0;
}