#include <iostream>
#include <atomic>
#include <thread>
#include <vector>
#include <chrono>

constexpr int ThreadCount = 4;
constexpr int Iterations = 1000000;

std::atomic<int> count{ 0 };


void Worker(std::memory_order order)
{
    // TODO：循环 Iterations 次
    // 使用指定的 memory_order 执行 fetch_add
    for (int i = 0; i < Iterations; i++)
    {
        count.fetch_add(1,order);
    }
}

void Benchmark(std::memory_order order)
{
    // TODO 1：将 count 重置为 0
    count.store(0);
    // TODO 2：记录开始时间
    auto start = std::chrono::steady_clock::now();
    // TODO 3：创建 ThreadCount 个线程
    // 所有线程执行 Worker(order)
    std::vector<std::thread> workers;

    workers.reserve(ThreadCount);

    for (int i = 0; i < ThreadCount; ++i)
    {
        workers.emplace_back(Worker, order);
    }

    for (auto& worker : workers)
    {
        worker.join();
    }
    // TODO 5：记录结束时间
    auto end = std::chrono::steady_clock::now();
    // TODO 6：输出 count 和执行耗时
    auto elapsed = std::chrono::duration_cast<
        std::chrono::milliseconds
    >(end - start);
    std::cout <<"Count:"<< count.load() << "\n";
    std::cout <<"Time:"<< elapsed.count() << " ms\n";
}

int main()
{
    std::cout << "Seq_cst:\n";
    Benchmark(std::memory_order_seq_cst);

    std::cout << "Relaxed:\n";
    Benchmark(std::memory_order_relaxed);

    return 0;
}