#include <iostream>
#include <unordered_set>

int main()
{
    std::unordered_set<int> requestIDs;

    std::cout << "Size: "
        << requestIDs.size() << std::endl;

    std::cout << "Bucket count: "
        << requestIDs.bucket_count() << std::endl;

    std::cout << "Load factor: "
        << requestIDs.load_factor() << std::endl;

    std::cout << "Max load factor: "
        << requestIDs.max_load_factor() << std::endl;

    requestIDs.max_load_factor(0.7f);
	std::cout << requestIDs.max_load_factor() << std::endl;
    requestIDs.reserve(1000);

    std::cout<< requestIDs.bucket_count() << std::endl;
    std::cout << requestIDs.load_factor() << std::endl;

	for (int i = 0; i < 1000; ++i)
	{
		requestIDs.insert(i);
	}

	std::cout << requestIDs.bucket_count() << std::endl;
	std::cout << requestIDs.size() << std::endl;
	std::cout << requestIDs.load_factor() << std::endl;

	requestIDs.rehash(2000);
	std::cout << requestIDs.bucket_count() << std::endl;
	std::cout << requestIDs.size() << std::endl;
	std::cout << requestIDs.load_factor() << std::endl;

    return 0;
}