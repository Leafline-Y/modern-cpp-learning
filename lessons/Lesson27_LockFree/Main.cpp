#include <iostream>
#include <atomic>
#include <thread>
#include <vector>

class LockFreeCounter
{
private:
    std::atomic<int> m_Count{ 0 };

public:
    void Increment()
    {
        int expected = m_Count.load(std::memory_order_relaxed);

        while (!m_Count.compare_exchange_weak(
            expected,
            expected + 1,
            std::memory_order_relaxed))
        {
        }
    }

    int GetValue() const
    {
        // TODO 3：读取计数器
        return m_Count.load(std::memory_order_relaxed);
    }

    bool IsLockFree() const
    {
        // TODO 4：判断是否无锁
        return m_Count.is_lock_free();
    }
};

int main()
{
    LockFreeCounter counter;

    constexpr int ThreadCount = 4;
    constexpr int Iterations = 1000000;

    std::vector<std::thread> workers;

    for (int i = 0; i < ThreadCount; ++i)
    {
        workers.emplace_back([&counter] {
            for (int j = 0; j < Iterations; ++j)
            {
                counter.Increment();
            }
            });
    }

    for (auto& worker : workers)
    {
        worker.join();
    }

    std::cout << "Count: "
        << counter.GetValue() << '\n';

    std::cout << "Lock Free: "
        << std::boolalpha
        << counter.IsLockFree() << '\n';

    return 0;
}