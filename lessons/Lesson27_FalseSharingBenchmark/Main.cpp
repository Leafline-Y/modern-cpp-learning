#include <iostream>
#include <atomic>
#include <thread>
#include <chrono>
#include <cstdint>
#include<functional>

constexpr int Iterations = 10000000;

class alignas(64) NormalCounters
{
public:
    std::atomic<int> a{ 0 };
    std::atomic<int> b{ 0 };
};

class AlignedCounters
{
public:
    alignas(64) std::atomic<int> a{ 0 };
    alignas(64) std::atomic<int> b{ 0 };
};

void Worker(std::atomic<int>& counter)
{
    // TODO：循环 Iterations 次
    for (int i = 0; i < Iterations; i++)
    {
        counter.fetch_add(1, std::memory_order_relaxed);
    }
    // TODO：使用 relaxed 执行 fetch_add
}

template<typename T>
void Benchmark()
{
    T counters;

    // TODO 1：输出 sizeof(T)
    std::cout << "Sizeof:" << sizeof(T) << '\n';
    // TODO 2：输出 alignof(T)
    std::cout << "Aligof:" << alignof(T) << '\n';
    // TODO 3：输出 counters.a 和 counters.b 的地址
    std::cout << "A:" << &counters.a << "B:" << &counters.b << '\n';
    // TODO 4：记录开始时间
    auto start = std::chrono::steady_clock::now();
    // TODO 5：创建两个线程
    // t1 执行 Worker(counters.a)
    // t2 执行 Worker(counters.b)
    std::thread t1(Worker, std::ref(counters.a));
    std::thread t2(Worker, std::ref(counters.b));
    // TODO 6：等待两个线程执行结束
    t1.join();
    t2.join();
    // TODO 7：记录结束时间
    auto end = std::chrono::steady_clock::now();
    // TODO 8：输出两个计数器的值
    std::cout << "One: "
        << counters.a.load(std::memory_order_relaxed) << '\n';
    std::cout << "Two: "
        << counters.b.load(std::memory_order_relaxed) << '\n';
    // TODO 9：计算并输出耗时（毫秒）
    auto elapsed = std::chrono::duration_cast<
        std::chrono::milliseconds
    >(end - start);
    std::cout << "Time:" << elapsed.count() << "ms" << '\n';
}

int main()
{
    std::cout << "===== Normal Counters =====\n";
    Benchmark<NormalCounters>();

    std::cout << "\n===== Aligned Counters =====\n";
    Benchmark<AlignedCounters>();

    return 0;
}