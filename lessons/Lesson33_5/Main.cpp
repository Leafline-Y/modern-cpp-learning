#include <iostream>
#include <fstream>
#include <filesystem>
#include <string_view>

namespace fs = std::filesystem;

bool SaveLog(
    const fs::path& path,
    std::string_view message)
{
    try
    {
        std::ofstream out;

        out.exceptions(
            std::ios::failbit | std::ios::badbit
        );

        out.open(path, std::ios::app);

        out << message << '\n';

        out.close();

        return true;
    }
    catch (const std::ios_base::failure& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return false;
    }
}

int main()
{
    bool r1 = SaveLog(
        "inference.log",
        "Request 1001 completed"
    );

    bool r2 = SaveLog(
        "inference.log",
        "Request 1002 completed"
    );

    bool r3 = SaveLog(".", "Test error");

    
    std::cout << std::boolalpha;

    std::cout << "Test 1: " << r1 << '\n';
    std::cout << "Test 2: " << r2 << '\n';
    std::cout << "Test 3: " << r3 << '\n';

    return 0;
}