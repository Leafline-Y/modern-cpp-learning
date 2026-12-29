#include <iostream>
#include <vector>

int main()
{
    std::vector<int> v;

    std::cout << "Initial size: "
        << v.size() << std::endl;

    std::cout << "Initial capacity: "
        << v.capacity() << std::endl;

    // TODO 1：添加三个元素
    // 10、20、30
	v.push_back(10);
	v.push_back(20);
	v.push_back(30);
    // TODO 2：输出 size 和 capacity
	std::cout << "Size after adding 3 elements: "
		<< v.size() << std::endl;
	std::cout << "Capacity after adding 3 elements: "
		<< v.capacity() << std::endl;
    // TODO 3：继续添加两个元素
    // 40、50
	v.push_back(40);
	v.push_back(50);

    // TODO 4：再次输出 size 和 capacity
	std::cout << "Size after adding 5 elements: "
		<< v.size() << std::endl;
	std::cout << "Capacity after adding 5 elements: "
		<< v.capacity() << std::endl;

	std::vector<int> a;

	a.reserve(10);

	// TODO 1：输出 a.size()
	std::cout << "Size of a after reserve: "
		<< a.size() << std::endl;
	// TODO 2：输出 a.capacity()
	std::cout << "Capacity of a after reserve: "
		<< a.capacity() << std::endl;
	std::vector<int> b;

	b.resize(5);

	// TODO 3：输出 b.size()
	std::cout << "Size of b after resize: "
		<< b.size() << std::endl;
	// TODO 4：输出 b.capacity()
	std::cout << "Capacity of b after resize: "
		<< b.capacity() << std::endl;
	// TODO 5：使用 for 循环输出全部元素
	for (int i = 0; i < b.size(); ++i)
	{
		std::cout << "Element at index " << i << ": " << b[i] << std::endl;
	}
    return 0;
}
