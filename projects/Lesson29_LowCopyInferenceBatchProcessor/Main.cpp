#include <iostream>
#include <vector>
#include <string>
#include <string_view>
#include <span>
#include <ranges>
#include <algorithm>
#include <functional>
#include <utility>
#include <cstddef>
#include<stdexcept>

class InferenceRequest
{
private:
    std::string m_Id;
    std::vector<int> m_Tokens;

public:
    InferenceRequest(std::string id,
        std::vector<int> tokens)
        : m_Id(std::move(id)),
        m_Tokens(std::move(tokens))
    {
    }

    std::string_view GetId() const
    {
        return m_Id;
    }

    std::span<const int> GetTokens() const
    {
        return m_Tokens;
    }

    std::size_t GetTokenCount() const
    {
        return m_Tokens.size();
    }
};

void PrintPreview(
    std::span<const int> tokens,
    std::size_t maxCount)
{
    std::size_t count = std::min(tokens.size(), maxCount);

    auto preview = tokens.first(count);
    
    std::cout << "Preview: ";
    for (int token : preview)
    {
        std::cout << token << " ";
    }

    std::cout << '\n';
}

void ProcessBatch(
    std::span<InferenceRequest> requests,
    std::size_t minTokens,
    std::ptrdiff_t maxRequests)
{
    if (maxRequests < 0)
    {
        throw std::invalid_argument(
            "maxRequests must not be negative"
        );
    }
    std::ranges::sort(requests, std::ranges::greater{},
        & InferenceRequest::GetTokenCount);
    
    auto numbers = requests | 
        std::views::filter([minTokens](const InferenceRequest& r){
        return r.GetTokenCount() >= minTokens;
            }) | std::views::take(maxRequests);


    std::size_t total = 0;
    std::size_t count = 0;
    for (const auto& req : numbers)
    {
        std::cout << "ID: " << req.GetId() << " TokenCount: " << req.GetTokenCount() << "\n";
        PrintPreview(req.GetTokens(), 3);
        total += req.GetTokenCount();
        count++;
    }
    std::cout << "Count: " << count
        << " TotalTokens: " << total << '\n';
}

int main()
{
    std::vector<InferenceRequest> requests;

    requests.reserve(5);

    requests.emplace_back(
        "req-001",
        std::vector<int>{101, 102, 103}
    );

    requests.emplace_back(
        "req-002",
        std::vector<int>{201, 202, 203, 204, 205, 206}
    );

    requests.emplace_back(
        "req-003",
        std::vector<int>{301, 302}
    );

    requests.emplace_back(
        "req-004",
        std::vector<int>{401, 402, 403, 404}
    );

    requests.emplace_back(
        "req-005",
        std::vector<int>{501}
    );
    ProcessBatch(requests, 0, 10);
    return 0;
}