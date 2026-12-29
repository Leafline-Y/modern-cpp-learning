#include <iostream>
#include <vector>

int main()
{
    std::vector<int> v;

    // 1. 预留至少 3 个元素的容量
    v.reserve(3);

    // 2. 填满当前容量
    // TODO：使用 while 循环
    // 条件：v.size() < v.capacity()
    // 每次 push_back 一个整数
	while (v.size() < v.capacity()) {
		v.push_back(v.size());
	}

    // 3. 输出扩容前的 size 和 capacity
    std::cout << "Before size: " << v.size() << ", capacity: " << v.capacity() << std::endl;


    // 4. 输出扩容前的 data() 地址
    std::cout << "Before data: "<< static_cast<const void*>(v.data())<< std::endl;

    // 5. 保存扩容前的 capacity
    // TODO：定义 oldCapacity
    size_t oldCapacity = v.capacity();


    // 6. 再添加一个元素，触发扩容
    // TODO：push_back(999)
	v.push_back(999);

    // 7. 输出扩容后的 size 和 capacity
	std::cout << "After size: " << v.size() << ", capacity: " << v.capacity() << std::endl; 

    // 8. 输出扩容后的 data() 地址
	std::cout << "After data: "<< static_cast<const void*>(v.data())<< std::endl;

    // 9. 判断 capacity 是否发生增长
    if (v.capacity() > oldCapacity) {
        std::cout << "Capacity has increased." << std::endl;
    } else {
        std::cout << "Capacity has not increased." << std::endl;
    }

    return 0;
}
