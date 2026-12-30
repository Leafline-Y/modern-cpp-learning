#include<iostream>
#include <span>
#include <chrono>
#include<fstream>
#include<filesystem>
#include<cstdint>
#include <vector>
#include <utility>

namespace fs = std::filesystem;

bool WriteSequential(
    const fs::path& path,
    std::span<const std::uint32_t> tokens)
{
    std::ofstream out(path, std::ios::binary);

    if (!out)
    {
        return false;
    }

    for (const auto& token : tokens)
    {
        if (!out.write(
            reinterpret_cast<const char*>(&token),
            sizeof(token)))
        {
            return false;
        }
    }

    out.close();

    return static_cast<bool>(out);
}

bool WriteBulk(
    const fs::path& path,
    std::span<const std::uint32_t> tokens)
{
    std::ofstream out(path, std::ios::binary);

    if (!out)
    {
        return false;
    }

    if (!out.write(
        reinterpret_cast<const char*>(tokens.data()),
        static_cast<std::streamsize>(tokens.size_bytes())))
    {
        return false;
    }

    out.close();

    return static_cast<bool>(out);
}

template<typename F>
bool Benchmark(const char* name, F&& workload)
{
    auto start = std::chrono::steady_clock::now();

    bool success = std::forward<F>(workload)();

    auto end = std::chrono::steady_clock::now();

    double milliseconds =
        std::chrono::duration<double, std::milli>(
            end - start
        ).count();

    std::cout << "===== " << name << " =====\n";

    if (!success)
    {
        std::cout << "Write failed!\n";
        return false;
    }

    std::cout << "Time: "
        << milliseconds << " ms\n\n";

    return true;
}

int main()
{
    constexpr std::size_t TokenCount = 1000000;

    std::vector<std::uint32_t> tokens(TokenCount);

    for (std::size_t i = 0; i < tokens.size(); ++i)
    {
        tokens[i] = static_cast<std::uint32_t>(i);
    }

    // 测试1：逐个写入
    if (!Benchmark("Sequential", [&] {
        return WriteSequential("sequential.bin", tokens);
        }))
    {
        return 1;
    }

    // 测试2：批量写入
    if (!Benchmark("Bulk", [&] {
        return WriteBulk("bulk.bin", tokens);
        }))
    {
        return 1;
    }

    std::cout << "Sequential file size: "
        << fs::file_size("sequential.bin")
        << " bytes\n";

    std::cout << "Bulk file size: "
        << fs::file_size("bulk.bin")
        << " bytes\n";

    return 0;
}