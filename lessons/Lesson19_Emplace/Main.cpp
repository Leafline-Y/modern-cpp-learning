#include<iostream>
#include<string>
#include<map>
#include <utility>
int main()
{ 
	std::map<int, std::string> students;

	auto result = students.emplace(1001, "Alice");

	if (result.second)
	{
		std::cout << "Student added successfully." << std::endl;

	}
	else
	{
		std::cout << "Student with ID 1001 already exists:"<<result.first->second << std::endl;
	}
	students.emplace(1001, "Bob");
	students.insert(std::make_pair(1002, "Charlie"));
	std::cout << "Student with ID 1001: " << students[1001] << std::endl;
	std::cout << "Student with ID 1002: " << students[1002] << std::endl;
	std::cout << "Total number of students: " << students.size() << std::endl;
}