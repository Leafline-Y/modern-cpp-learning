#include <iostream>
#include <atomic>
#include <thread>
#include <vector>
#include <unordered_map>
#include <cstddef>
#include<memory>

class TokenCounter
{
private:
    // 批量提交阈值
    static constexpr std::size_t BatchSize = 1000;

    // 全局 Token 计数器
    std::atomic<std::size_t> totalTokens{ 0 };

    // 获取当前线程的局部计数表
    static std::unordered_map<
        const TokenCounter*,
        std::size_t
    >& LocalCounts()
    {
        static thread_local std::unordered_map<
            const TokenCounter*,
            std::size_t
        > counts;

        return counts;
    }

public:

    // TODO 1：RecordToken()
    void RecordToken()
    {
        auto& local = LocalCounts()[this];
        ++local;
        if (local >= BatchSize)
        {
            totalTokens.fetch_add(local,std::memory_order_relaxed);
            local = 0;
        }
        
    }
    // TODO 2：Flush()
    void Flush()
    {
        auto& counts = LocalCounts();

        // TODO 1：使用 find(this) 查找当前对象的局部计数
        auto it = counts.find(this);
        // TODO 2：判断迭代器是否等于 counts.end()
        if (it == counts.end()) return;
        // TODO 3：使用 fetch_add() 提交剩余计数
        // 使用 memory_order_relaxed
        totalTokens.fetch_add(it->second, std::memory_order_relaxed);
        // TODO 4：使用 erase() 删除当前对象的局部计数记录
        counts.erase(it);
    }
    // TODO 3：GetTotal()
    std::size_t GetTotal() const
    {
        return totalTokens.load(std::memory_order_relaxed);
    }
};

int main()
{
    TokenCounter counter;

    constexpr int ThreadCount = 4;
    constexpr int TokensPerThread = 1000500;

    std::vector<std::thread> workers;
    workers.reserve(ThreadCount);

    for (int i = 0; i < ThreadCount; ++i)
    {
        workers.emplace_back([&counter]()
            {
                for (int j = 0; j < TokensPerThread; ++j)
                {
                    counter.RecordToken();
                }

                counter.Flush();

                // 测试重复 Flush 是否安全
                counter.Flush();
            });
    }

    for (auto& worker : workers)
    {
        worker.join();
    }

    std::cout << "Expected: "
        << ThreadCount * TokensPerThread << '\n';

    std::cout << "Actual: "
        << counter.GetTotal() << '\n';

    return 0;
}