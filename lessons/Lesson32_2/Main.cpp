#include <iostream>
#include <memory_resource>
#include <vector>
#include <cstddef>
#include <atomic>
#include<thread>
#include <functional>

const int ThreadCount = 4;
constexpr int TasksPerThread = 1000;

class CountingResource
    : public std::pmr::memory_resource
{
private:
    std::pmr::memory_resource* m_Upstream =
        std::pmr::new_delete_resource();

    std::atomic<std::size_t> m_Allocations{ 0 };
    std::atomic<std::size_t> m_Deallocations{ 0 };

protected:
    void* do_allocate(
        std::size_t bytes,
        std::size_t alignment) override
    {
        void* p=m_Upstream->allocate(bytes, alignment);
 
        m_Allocations.fetch_add(1, std::memory_order_relaxed);

        return p;
    }

    void do_deallocate(
        void* p,
        std::size_t bytes,
        std::size_t alignment) override
    {

        m_Upstream->deallocate(p, bytes, alignment);

        m_Deallocations.fetch_add(1, std::memory_order_relaxed);
    }

    bool do_is_equal(
        const std::pmr::memory_resource& other
    ) const noexcept override
    {
        return this == &other;
    }

public:
    std::size_t GetAllocations() const
    {
        return m_Allocations.load(std::memory_order_relaxed);
    }

    std::size_t GetDeallocations() const
    {
        return m_Deallocations.load(std::memory_order_relaxed);
    }
};

void Worker(
    std::pmr::memory_resource* resource,
    std::atomic<std::size_t>& completed)
{
    for (int i = 0; i < TasksPerThread; ++i)
    {
        {
            // TODO 1：创建使用 resource 的 pmr::vector<int>
            std::pmr::vector<int>tokens(resource);
            // TODO 2：reserve(32)
            tokens.reserve(32);
            // TODO 3：插入32个Token
            for (int i = 0; i < 32; i++)
            {
                tokens.emplace_back(i + 1);
            }
        }

        // TODO 4：使用 relaxed 增加完成任务计数
        completed.fetch_add(1, std::memory_order_relaxed);
    }
}


int main()
{
    CountingResource resource;

    {
        std::pmr::vector<int> tokens(&resource);

        tokens.reserve(1000);

        for (int i = 0; i < 1000; ++i)
        {
            tokens.emplace_back(i);
        }

        std::cout << "Size: "
            << tokens.size() << '\n';
    }

    std::cout << "Allocations: "
        << resource.GetAllocations() << '\n';

    std::cout << "Deallocations: "
        << resource.GetDeallocations() << '\n';
    std::cout << '\n';

    {
        CountingResource upstream;

        alignas(std::max_align_t)
            std::byte buffer[8192];

        std::pmr::monotonic_buffer_resource arena(
            buffer,
            sizeof(buffer),
            &upstream
        );

        {

            std::pmr::vector<int>tokens(&arena);
 
            tokens.reserve(1000);

            for (int i = 0; i < 1000; i++)
            {
                tokens.emplace_back(i + 1);
            }

            std::cout << "Size: " << tokens.size()<<'\n';
        }

        std::cout << "Upstream allocations: "
            << upstream.GetAllocations() << '\n';

        arena.release();


        {
    
            std::pmr::vector<int>tokens(&arena);

            tokens.reserve(10000);

            for (int i = 0; i < 10000; i++)
            {
                tokens.emplace_back(i + 1);
            }
        }

        std::cout << "Upstream allocations: "
            << upstream.GetAllocations() << '\n';

        std::cout << "Before release: "
            << upstream.GetDeallocations() << '\n';


        arena.release();
        std::cout << "After release: "
            << upstream.GetDeallocations() << '\n';
    }
    std::cout << '\n';
    
    {
        CountingResource upstream;
        std::pmr::pool_options options;

        options.max_blocks_per_chunk = 32;
        options.largest_required_pool_block = 256;

        std::pmr::unsynchronized_pool_resource pool(
            options,
            &upstream
        );

        constexpr std::size_t BlockSize = 64;

        // TODO 1：分配一个64字节的Block
        auto p = pool.allocate(BlockSize);
        // TODO 2：归还这个Block
        pool.deallocate(p, BlockSize);
        std::cout << "Initial allocations: "
            << upstream.GetAllocations() << '\n';

        for (int i = 0; i < 1000; ++i)
        {
            // TODO 3：分配64字节内存
            // TODO 4：立即归还内存
            void* block = pool.allocate(BlockSize);
            pool.deallocate(block, BlockSize);
        }

        std::cout << "Final allocations: "
            << upstream.GetAllocations() << '\n';

        std::cout << "Before release: "
            << upstream.GetDeallocations() << '\n';

        // TODO 5：统一释放内存池
        pool.release();
        std::cout << "After release: "
            << upstream.GetDeallocations() << '\n';
    }
    std::cout << '\n';
    {
        CountingResource upstream;
        std::atomic<std::size_t> completed{ 0 };

        {
            std::pmr::synchronized_pool_resource pool(
                &upstream
            );

            {
                std::vector<std::jthread> workers;

                workers.reserve(ThreadCount);

                for (int i = 0; i < ThreadCount; ++i)
                {
                    // TODO 5：创建 Worker 线程
                    // 所有线程共享 pool 和 completed
                    workers.emplace_back(Worker,&pool,std::ref(completed));
                }

            } // jthread 自动 join

            std::cout << "Completed: "
                << completed.load() << '\n';

            std::cout << "Upstream allocations: "
                << upstream.GetAllocations() << '\n';

            // TODO 6：统一释放内存池
            pool.release();
        }

        std::cout << "Upstream deallocations: "
            << upstream.GetDeallocations() << '\n';
    }
    return 0;
}