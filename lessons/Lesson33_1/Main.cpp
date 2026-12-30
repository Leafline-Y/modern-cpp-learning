#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <cstddef>
#include <array>
#include <cstdint>


namespace fs = std::filesystem;


int main()
{
    // TODO 1：获取并输出当前工作目录
    std::cout << "Current: " << fs::current_path() << '\n';
    // TODO 2：定义根目录 data
    fs::path root = "data";

    // TODO 3：使用 / 运算符创建两个路径
    // data/traces
    // data/logs
    fs::path traces = root / "traces";
    fs::path logs = root / "logs";
    // TODO 4：使用 create_directories 创建目录
    fs::create_directories(traces);
    fs::create_directories(logs);
    // TODO 5：使用 exists 和 is_directory
    // 验证 traces 目录是否创建成功
    if (fs::exists(traces) && fs::is_directory(traces))
    {
        std::cout << "Success!" << '\n';
    }
    // TODO 6：拼接请求文件路径
    // data/traces/requests.bin
    fs::path r = traces / "requests.bin";
    // TODO 7：输出文件名、主文件名、扩展名和父目录
    std::cout << r.parent_path() << '\n';
    std::cout << r.filename() << '\n';
    std::cout << r.stem() << '\n';
    std::cout << r.extension() << '\n';

    fs::path file = traces / "requests.txt";

    {
        std::ofstream out(file);

        // TODO 1：判断文件是否成功打开
        if (!out)
        {
            std::cerr << "Failed to open file!\n";
            return 1;
        }
        // TODO 2：写入三个请求
        // req-001 128
        // req-002 256
        // req-003 512
        out << "req-001" << ' ' << 128 << '\n';
        out << "req-002" << ' ' << 256 << '\n';
        out << "req-003" << ' ' << 512 << '\n';
    } // 自动关闭文件

    {
        std::ifstream in(file);

        // TODO 3：判断文件是否成功打开
        if (!in)
        {
            std::cerr << "Failed to open input file!\n";
            return 1;
        }

        std::string id;
        std::size_t tokenCount;

        std::size_t totalTokens = 0;
        std::size_t requestCount = 0;

        // TODO 4：使用 while 循环读取请求
        // TODO 5：输出每个请求的信息
        // TODO 6：累计请求数量和 Token 数量
        while (in >> id >> tokenCount)
        {
            std::cout << id << ": " << tokenCount << '\n';
            requestCount++;
            totalTokens += tokenCount;
        }

        std::cout << "Total Requests: "
            << requestCount << '\n';

        std::cout << "Total Tokens: "
            << totalTokens << '\n';
    }

    fs::path binaryFile = traces / "tokens.bin";

    {
        std::array<std::uint32_t, 3> tokens = {
            128, 256, 512
        };

        // TODO 1：以二进制模式打开输出文件
        std::ofstream out(binaryFile, std::ios::binary);
        // TODO 2：检查文件打开状态
        // TODO 3：使用 write() 一次性写入整个数组
        if (out)
        {
            out.write(reinterpret_cast<const char* >(tokens.data()),
                tokens.size() * sizeof(std::uint32_t)
            );
        }
        
    }
    {
        // TODO 4：以二进制模式打开输入文件，并检查状态
        std::ifstream in(binaryFile,std::ios::binary);
        if (!in)
        {
            std::cerr << "Failed to open file!" << '\n';
            return 1;
        }
        std::array<std::uint32_t, 3> tokens{};

        // TODO 5：使用 read() 读取整个数组
        in.read(reinterpret_cast<char*>(tokens.data()),
            tokens.size() * sizeof(std::uint32_t));
        // TODO 6：检查读取是否成功
        // TODO 7：遍历并输出数组
        if (in)
        {
            for (const auto& p : tokens)
            {
                std::cout << "Tokens: " << p << '\n';
            }
        }
    }
    {
        std::ifstream in(binaryFile, std::ios::binary);

        if (!in)
        {
            std::cerr << "Failed to open file!\n";
            return 1;
        }

        std::uint32_t value = 0;

        // 跳转到第二个元素（下标1）
        in.seekg(sizeof(std::uint32_t), std::ios::beg);

        // 读取该位置的数据
        in.read(
            reinterpret_cast<char*>(&value),
            sizeof(value)
        );

        if (!in)
        {
            std::cerr << "Failed to read data!\n";
            return 1;
        }

        std::cout << "Random access: "
            << value << '\n';
    }

    return 0;
}