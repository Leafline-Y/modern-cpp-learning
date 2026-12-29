#include <iostream>
#include <optional>
#include <unordered_map>
#include <cstddef>
#include <variant>
#include <string>

using InferenceResult = std::variant<int,double,std::string>;

InferenceResult Inference(int requestId)
{
    if (requestId == 1001) return 128;
    
    else return "Request not found!";
}

template<typename... Ts>
class Overloaded : public Ts...
{
public:
    using Ts::operator()...;
};

template<typename... Ts>
Overloaded(Ts...) -> Overloaded<Ts...>;

void PrintResult(const InferenceResult& result)
{
    std::visit(
        Overloaded{
            [](int value)
            {
                std::cout << "Token Count: "
                          << value << '\n';

            },
            [](double value)
            {
                std::cout << "Latency: "
                    << value << '\n';
            },
            [](const std::string& error)
            {
                std::cout << "Error: "
                          << error << '\n';
            }
        },
        result
    );
}


std::optional<std::size_t> FindTokenCount(
    const std::unordered_map<int, std::size_t>& requests,
    int requestId)
{
    
    auto it = requests.find(requestId);
    
    if (it != requests.end())
    {
        return it->second;
    }
    else return std::nullopt;

}

class Request
{
private:
    int m_Id;

public:
    explicit Request(int id)
        : m_Id(id)
    {
        std::cout << "Constructed: " << m_Id << '\n';
    }

    ~Request()
    {
        std::cout << "Destroyed: " << m_Id << '\n';
    }
};

int main()
{
    {
        std::unordered_map<int, std::size_t> requests = {
            { 1001, 128 },
            { 1002, 256 },
            { 1003, 0 }
        };

        for (int id : {1001, 1003, 9999})
        {
            auto result = FindTokenCount(requests, id);

            if (result)
            {
                std::cout << "Token Count: " << result.value() << '\n';
            }
            else std::cout << "Request not found!\n";
        }
    }
    std::cout << '\n';
    {
        std::optional<Request> request;

        std::cout << "Begin\n";

        request.emplace(1001);

        request.emplace(1002);

        request.reset();

        std::cout << "End\n";
    }
    std::cout << '\n';
    {
        auto r1 = Inference(1001);
        auto r2 = Inference(9999);

        PrintResult(r1);
        PrintResult(r2);
    }
    std::cout << '\n';
    {
        InferenceResult r1 = 128;
        InferenceResult r2 = 25.5;
        InferenceResult r3 = std::string("Inference failed!");

        PrintResult(r1);
        PrintResult(r2);
        PrintResult(r3);
    }
    std::cout << '\n';
    return 0;
}