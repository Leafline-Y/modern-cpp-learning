#include <iostream>
#include <unordered_set>
#include <string>
#include <utility>
#include <functional>
#include <cstddef>

class Request
{
private:
    std::string m_Id;
    std::size_t m_TokenCount;

public:
    Request(std::string id, std::size_t count)
        : m_Id(std::move(id)), m_TokenCount(count)
    {
    }

    const std::string& GetId() const
    {
        return m_Id;
    }

    std::size_t GetTokenCount() const
    {
        // TODO
		return m_TokenCount;
    }

};

class RequestHash
{
public:
    std::size_t operator()(const Request& request) const
    {
        // TODO：根据 Request ID 计算 Hash
        return std::hash<std::string>{}(request.GetId());
    }
};

class RequestEqual
{
public:
    bool operator()(const Request& lhs,const Request& rhs ) const
    {
        // TODO：比较两个 Request 的 ID
		return lhs.GetId() == rhs.GetId();
    }
};

int main()
{
    std::unordered_set<Request, RequestHash, RequestEqual> requests;
    requests.emplace("req-001", 128);
    auto result = requests.emplace("req-001", 512);
    requests.emplace("req-002", 128);

    if (result.second)
    {
		std::cout << "Request added successfully." << std::endl;

	}
    else
    {
        std::cout << "Request already exists." << std::endl;
    }
	std::cout << "Total requests: " << requests.size() << std::endl;

	for (const auto& request : requests)
	{
		std::cout << "Request ID: " << request.GetId() << ", Token Count: " << request.GetTokenCount() << std::endl;
	}
}