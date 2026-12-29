#include <iostream>
#include <new>
#include <cstddef>
#include <cstdint>

struct alignas(64) CacheLineData1
{
    int value;
};

struct alignas(64) CacheLineData
{
    int value;

    CacheLineData(int v)
        : value(v)
    {
        std::cout << "Constructor called." << std::endl;
    }

    ~CacheLineData()
    {
        std::cout << "Destructor called." << std::endl;
    }
};

int main()
{
    // Step 1：创建对象，保存指针
    CacheLineData1* p = new CacheLineData1{ 100 };

    // Step 2：查看大小和对齐要求
    std::cout << "Size: "
        << sizeof(CacheLineData1) << '\n';

    std::cout << "Alignment: "
        << alignof(CacheLineData1) << '\n';

    // Step 3：获取整数形式的地址
    std::uintptr_t address =
        reinterpret_cast<std::uintptr_t>(p);

    // Step 4：检查对齐
    std::cout << "Address % 64: "
        << address % 64 << '\n';

    // Step 5：释放对象
    delete p;

    // TODO 1：使用 ::operator new 分配内存
    // 要求：sizeof(CacheLineData)
    // 对齐：std::align_val_t{64}
	void* raw = ::operator new(sizeof(CacheLineData), std::align_val_t{ 64 });
    // TODO 2：输出原始内存地址
    std::cout << "Raw memory address: " << raw << '\n';
    // TODO：使用 Placement New
    CacheLineData* p1 = :: new(raw) CacheLineData{ 100 };
	std::cout << p1->value << std::endl;
	auto address1 = reinterpret_cast<std::uintptr_t>(p1);
	if (address1 % 64 == 0)
	{
		std::cout << "Address is aligned to 64 bytes." << std::endl;
	}
	else
	{
		std::cout << "Address is NOT aligned to 64 bytes." << std::endl;
	}
    // TODO：调用析构函数
	p1->~CacheLineData();
    // TODO：使用匹配的 aligned delete 释放内存
    ::operator delete(raw, std::align_val_t{ 64 });
    return 0;
}