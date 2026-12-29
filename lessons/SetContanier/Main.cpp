#include <iostream>
#include <set>
#include <unordered_set>

class ConstantHash
{
public:
	std::size_t operator()(int key) const
	{
		return 0;
	}
};

int main() {
	std::set<int> studentIDs;
	std::unordered_set<int> studentIDsUnordered;

	studentIDsUnordered.insert(201);
	studentIDsUnordered.insert(202);
	studentIDsUnordered.insert(203);
	auto result1 = studentIDsUnordered.insert(201);	

	if(result1.second)
	{
		std::cout << "Student ID 201 inserted successfully." << std::endl;
	}
	else
	{
		std::cout << "Student ID 201 already exists in the set." << std::endl;
	}

	for (const auto& id : studentIDsUnordered)
	{
		std::cout << "Student ID in unordered set: " << id << std::endl;
	}


	studentIDs.insert(101);
	studentIDs.insert(102);
	studentIDs.insert(103);

	auto it = studentIDs.insert(101);

	if (it.second)
	{
		std::cout << "Student ID 101 inserted successfully." << std::endl;

	}
	else
	{
		std::cout << "Student ID 101 already exists in the set." << std::endl;
	}

	std::cout << "Student IDs in the set:" << std::endl;
	for (auto temp : studentIDs)
	{
		std::cout << temp << std::endl;
	}

	auto it1 = studentIDs.find(102);
	if (it1 != studentIDs.end())
	{
		std::cout << "Student ID 102 found in the set." << std::endl;
	}
	else
	{
		std::cout << "Student ID 102 not found in the set." << std::endl;
	}

	studentIDs.erase(103);	

	std::cout << "Size:" << studentIDs.size() << std::endl;

	std::unordered_set<int,ConstantHash> studentIDsConstantHash;
	studentIDsConstantHash.insert(301);
	studentIDsConstantHash.insert(302);
	studentIDsConstantHash.insert(303);

	std::cout << studentIDsConstantHash.bucket(301) << std::endl;
	std::cout << studentIDsConstantHash.bucket(302) << std::endl;
	std::cout << studentIDsConstantHash.bucket(303) << std::endl;

	std::cout << "301: " <<studentIDsConstantHash.bucket_size(studentIDsConstantHash.bucket(301)) << std::endl;
	std::cout << "302: " << studentIDsConstantHash.bucket_size(studentIDsConstantHash.bucket(301)) << std::endl;
	std::cout << "303: " << studentIDsConstantHash.bucket_size(studentIDsConstantHash.bucket(301)) << std::endl;

	std::cout << "Number of buckets: " << studentIDsConstantHash.bucket_count() << std::endl;
	std::cout << studentIDsConstantHash.load_factor() << std::endl;

	return 0;
}