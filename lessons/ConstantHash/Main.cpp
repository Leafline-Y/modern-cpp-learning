#include <iostream>
#include <string>
#include <unordered_map>

class ConstantHash
{
public:
    std::size_t operator()(int key) const
    {
        return 0;
    }
};

int main()
{
    std::unordered_map<int, std::string, ConstantHash> students;
	students.emplace(1001, "Alice");
	students.emplace(1002, "Bob");
	students.emplace(1003, "Charlie");
    std::cout << "Bucket count: " << students.bucket_count() << std::endl;
	std::cout << students.bucket(1001) << std::endl;
	std::cout << students.bucket(1002) << std::endl;
	std::cout << students.bucket(1003) << std::endl;
    auto index = students.bucket(1001);

    std::cout << "Bucket index: " << index << std::endl;

    std::cout << "Bucket size: "
        << students.bucket_size(index) << std::endl;

    std::cout << "Size: "
        << students.size() << std::endl;

    std::cout << "Bucket count: "
        << students.bucket_count() << std::endl;

    std::cout << "Load factor: "
        << students.load_factor() << std::endl;

    std::cout << "Max load factor: "
        << students.max_load_factor() << std::endl;
    students.max_load_factor(0.5f);
    std::cout<<students.load_factor() << std::endl;
    std::cout<<students.max_load_factor() << std::endl;
    std::cout << students.bucket_count() << std::endl;
    students.rehash(50);
    std::cout << students.load_factor() << std::endl;
    std::cout << students.bucket_count() << std::endl;
    students.reserve(1000);
	std::cout << students.bucket_count() << std::endl;
    return 0;
}