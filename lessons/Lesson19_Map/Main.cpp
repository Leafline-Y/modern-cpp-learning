#include<iostream>
#include<string>
#include<map>

int main()
{
	std::map<int, std::string> myMap;
	myMap[1001]="Alice";
	myMap[1002] = "Charlie"; 
	myMap[1003] = "Bob";

	for (auto p : myMap)
	{
		std::cout << p.first << " : " << p.second << std::endl;
	}

	auto p = myMap.find(1002);
	if (p != myMap.end())
	{
		std::cout << "Found: " << p->first << " : " << p->second << std::endl;
	}
	else
	{
		std::cout << "Not Found" << std::endl;
	}

	p = myMap.find(9999);
	if (p != myMap.end())
	{
		std::cout << "Found: " << p->first << " : " << p->second << std::endl;
	}
	else
	{
		std::cout << "Not Found" << std::endl;
	}

	std::cout << "Size of map: " << myMap.size() << std::endl; 

	return 0;
}