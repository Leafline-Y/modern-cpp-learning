#include <iostream>
#include <new>
#include <cstddef>
#include <cstdint>
#include <stack>
#include <array>
#include <stdexcept>


class MemoryPool
{
private:
    static constexpr std::size_t PoolSize = 1024;
    static constexpr std::size_t BlockSize = 64;
    static constexpr std::size_t BlockCount = PoolSize / BlockSize;
    std::array<bool, BlockCount> m_Used{};
    std::byte* m_Pool = nullptr;

    // 保存空闲 Block 的索引
    std::stack<std::size_t> m_FreeBlocks;

public:

    MemoryPool(const MemoryPool&) = delete;
    MemoryPool& operator=(const MemoryPool&) = delete;

    MemoryPool()
    {
        // 申请连续内存
        m_Pool = static_cast<std::byte*>(
            ::operator new(PoolSize, std::align_val_t{ BlockSize })
            );

        // TODO：初始化所有空闲 Block
        for (std::size_t i = BlockCount; i > 0; --i)
        {
            // 思考：这里应该 push 什么？
			m_FreeBlocks.push(i - 1);
        }
    }

    ~MemoryPool()
    {
        ::operator delete(m_Pool, std::align_val_t{ BlockSize });
    }

    void* Allocate()
    {
        // 1. 检查空闲栈是否为空
		if (m_FreeBlocks.empty())
		{
			throw std::bad_alloc();
		}
        // 2. 获取栈顶索引
		std::size_t blockIndex = m_FreeBlocks.top();

        // 3. 弹出索引
		m_FreeBlocks.pop();
        m_Used[blockIndex] = true;
        // 4. 根据索引计算 Block 地址
        auto blockAddress = m_Pool + (blockIndex * BlockSize);
        // 5. 返回地址
        return blockAddress;
    }

    void Deallocate(void* ptr)
    {
        if (ptr == nullptr)
        {
            throw std::invalid_argument("Null pointer");
        }
        // 1. 检查指针是否属于内存池
        std::uintptr_t poolStart =
            reinterpret_cast<std::uintptr_t>(m_Pool);
        std::uintptr_t address =
            reinterpret_cast<std::uintptr_t>(ptr);
		if (address < poolStart || address >= poolStart + PoolSize)
		{
            throw std::invalid_argument("Invalid pointer");
		}
        // 2. 计算指针相对于内存池的偏移量
		auto offset = address - poolStart;
        // 3. 检查是否位于 Block 起始位置
		if (offset % BlockSize != 0)
		{
			throw std::invalid_argument("Pointer is not at the start of a block");
		}
        // 4. 计算 Block 索引
		auto index = offset / BlockSize;
        // 5. 将索引放回空闲栈
        if (m_Used[index])
        {
			m_Used[index] = false;
			m_FreeBlocks.push(index);
		}
        else
        {
            throw std::invalid_argument("Block is already free");
        }
    }

};

struct alignas(64) RequestData
{
    int RequestId;
    std::size_t TokenCount;

    RequestData(int id, std::size_t tokens)
        : RequestId(id), TokenCount(tokens)
    {
        std::cout << "Request constructed: "
            << RequestId << '\n';
    }

    ~RequestData()
    {
        std::cout << "Request destroyed: "
            << RequestId << '\n';
    }
};

static_assert(sizeof(RequestData) <= 64);
static_assert(alignof(RequestData) <= 64);

int main()
{
	MemoryPool pool;
	
    void* raw1 = pool.Allocate();
    void* raw2 = pool.Allocate();
    void* raw3 = pool.Allocate();
    
    RequestData* r1 = ::new(raw1)RequestData{ 1001,128 };
    RequestData* r2 = ::new(raw2)RequestData{ 1002,256 };
    RequestData* r3 = ::new(raw3)RequestData{ 1003,512 };

    r2->~RequestData();
    pool.Deallocate(raw2);

    void* raw4 = pool.Allocate();
    if (raw4 == raw2)
    {
        std::cout << "Block successfully reused!" << '\n';
    }
    RequestData* r4 = ::new(raw4)RequestData{ 1004,1024 };

    r1->~RequestData();
    pool.Deallocate(raw1);
    r3->~RequestData();
    pool.Deallocate(raw3);
    r4->~RequestData();
    pool.Deallocate(raw4);

    /*constexpr std::size_t PoolSize = 1024;
    constexpr std::size_t BlockSize = 64;
    constexpr std::size_t BlockCount = PoolSize / BlockSize;

    // TODO 1：申请 1024 字节、64 字节对齐的内存
    std::byte* pool = static_cast<std::byte*>(::operator new(PoolSize, std::align_val_t(BlockSize)));

    // TODO 2：输出内存池大小
    std::cout << "Pool Size: "
        << PoolSize << '\n';

    // TODO 3：输出 Block 数量
    std::cout << "Block Count: "
        << BlockCount << '\n';

    // TODO 4：检查内存池首地址是否 64 字节对齐
    if (reinterpret_cast<std::uintptr_t>(pool) % BlockSize == 0) {
        std::cout << "Pool is properly aligned.\n";
    } else {
        std::cout << "Pool is not properly aligned.\n";
    }

    // TODO 5：释放内存池
    // 注意：必须使用匹配的 aligned delete
    ::operator delete(pool, std::align_val_t(BlockSize));

    // Step 2：遍历所有 Block
    for (std::size_t i = 0; i < BlockCount; ++i)
    {
        // 相对于内存池起始位置的偏移量
        std::size_t blockOffset = i * BlockSize;

        // 当前 Block 的起始地址
        auto blockAddress = pool + blockOffset;

        // 检查地址对齐
        std::size_t alignmentRemainder =
            reinterpret_cast<std::uintptr_t>(blockAddress) % BlockSize;

        std::cout << "Block " << i
            << ": Offset = " << blockOffset
            << ", Alignment = " << alignmentRemainder
            << '\n';
    }
    */
    return 0;
}