#include <iostream>
#include <fstream>
#include <string>

void PrintState(const std::istream& in)
{
    std::cout << std::boolalpha;

    std::cout << "Good: " << in.good() << '\n';
    std::cout << "EOF:  " << in.eof() << '\n';
    std::cout << "Fail: " << in.fail() << '\n';
    std::cout << "Bad:  " << in.bad() << '\n';

    std::cout << '\n';
}

int main()
{
    {
        std::ofstream out("test.txt");
        out << "100 200 ABC";
    }

    std::ifstream in("test.txt");

    int value = 0;

    std::cout << "===== Initial =====\n";
    PrintState(in);

    in >> value;
    std::cout << "Value: " << value << '\n';
    PrintState(in);

    in >> value;
    std::cout << "Value: " << value << '\n';
    PrintState(in);

    in >> value;
    std::cout << "Reading ABC:\n";
    PrintState(in);

    in.clear();

    std::string text;

    in >> text;

    std::cout << "Recovered: " << text << '\n';

    return 0;
}