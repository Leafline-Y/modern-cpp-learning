#include<iostream>
#include<set>
#include <algorithm>
#include <iterator>

int main()
{
	//集合运算
	std::set<int> A = { 1, 2, 3, 4 };
	std::set<int> B = { 3, 4, 5, 6 };

	std::set<int> result;

	std::set_intersection(A.begin(), A.end(), B.begin(), B.end(), std::inserter(result, result.begin()));
	for (const auto& elem : result)
	{
		std::cout << elem << " ";
	}
	std::cout << std::endl;
	//A - B 与 B - A 并不相同
	result.clear();
	std::set_difference(B.begin(), B.end(), A.begin(), A.end(), std::inserter(result, result.begin()));
	for (const auto& elem : result)
	{
		std::cout << elem << " ";
	}
	std::cout << std::endl;
	result.clear();
	std::set_difference(A.begin(), A.end(), B.begin(), B.end(), std::inserter(result, result.begin()));
	for (const auto& elem : result)
	{
		std::cout << elem << " ";
	}
	std::cout << std::endl;
	result.clear();
	std::set_union(A.begin(), A.end(), B.begin(), B.end(), std::inserter(result, result.begin()));
	for (const auto& elem : result)
	{
		std::cout << elem << " ";
	}

}