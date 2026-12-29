#include <iostream>
#include <memory_resource>
#include <vector>
#include <chrono>
#include <cstdint>
#include <utility>

constexpr int TaskCount = 50000;
constexpr int TokensPerTask = 128;

std::uint64_t RunWorkload(
    std::pmr::memory_resource* resource)
{
    std::uint64_t checksum = 0;

    for (int i = 0; i < TaskCount; ++i)
    {
        // TODO 1：创建使用 resource 的 pmr::vector<int>
        std::pmr::vector<int>tokens(resource);
        // TODO 2：reserve(TokensPerTask)
        tokens.reserve(TokensPerTask);
        // TODO 3：插入128个Token
        // Token的值为 i + j，其中j为0到127
        for (int j = 0; j < TokensPerTask; ++j) tokens.emplace_back(i + j);
        // TODO 4：累加 vector 的首尾元素
        checksum += tokens.front() + tokens.back();
    }

    return checksum;
}

template<typename F>
void Benchmark(const char* name, F&& workload)
{
    // 1. 记录开始时间
    auto start = std::chrono::steady_clock::now();

    // 2. 执行测试任务
    std::uint64_t checksum =
        std::forward<F>(workload)();

    // 3. 记录结束时间
    auto end = std::chrono::steady_clock::now();

    // 4. 计算耗时（秒）
    double seconds =
        std::chrono::duration<double>(end - start).count();

    // 5. 计算毫秒耗时和吞吐量
    double milliseconds = seconds * 1000.0;

    std::cout << "===== " << name << " =====\n";
    std::cout << "Time: " << milliseconds << " ms\n";

    if (seconds > 0.0)
    {
        double throughput = TaskCount / seconds;
        std::cout << "Throughput: "
            << throughput << " requests/s\n";
    }

    std::cout << "Checksum: " << checksum << "\n\n";
}


int main()
{
    // 测试1：普通堆内存分配
    Benchmark("Baseline", [] {
        return RunWorkload(
            std::pmr::new_delete_resource()
        );
        });

    // 测试2：Arena
    Benchmark("Arena", [] {
        std::pmr::monotonic_buffer_resource arena;

        return RunWorkload(&arena);
        });

    // TODO：测试3 unsynchronized_pool_resource
    Benchmark("Pool", [] {
        std::pmr::unsynchronized_pool_resource resource;
        return RunWorkload(&resource);
        });
    // TODO：测试4 synchronized_pool_resource
    Benchmark("SyncPool", [] {
        std::pmr::synchronized_pool_resource resource;
        return RunWorkload(&resource);
        });
    return 0;
}