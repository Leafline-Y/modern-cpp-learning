#include <iostream>
#include <unordered_set>
#include <string>
#include <utility>
#include <functional>
#include <cstddef>
#include <set>
#include <algorithm>
#include <iterator>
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
    bool operator()(const Request& lhs, const Request& rhs) const
    {
        // TODO：比较两个 Request 的 ID
        return lhs.GetId() == rhs.GetId();
    }
};


int main()
{
    std::unordered_set<Request, RequestHash, RequestEqual> requestCache;
    requestCache.max_load_factor(0.7f);
    requestCache.reserve(1000);
    //插入4个请求
    requestCache.emplace("req-001", 128);
    requestCache.emplace("req-002", 256);
    requestCache.emplace("req-003", 512);
    requestCache.emplace("req-004", 1024);
    requestCache.emplace("req-001", 2048);


    std::cout << requestCache.size() << std::endl;
    std::cout << requestCache.bucket_count() << std::endl;
    std::cout << "Load Factor: " << requestCache.load_factor() << std::endl;
    for (const auto& request : requestCache)
    {
        std::cout << "Request ID: " << request.GetId() << ", Token Count: " << request.GetTokenCount() << std::endl;
    }

    std::set<std::string> nodeA = {
    "req-001",
    "req-002",
    "req-003",
    "req-005"
    };

    std::set<std::string> nodeB = {
        "req-002",
        "req-003",
        "req-004",
        "req-006"
    };

    std::set<std::string> commonRequests;
    std::set<std::string> unionRequests;
    std::set<std::string> uniqueNodeARequests;
    std::set<std::string> uniqueNodeBRequests;
    std::set_intersection(
        // TODO 1：Node A 的起点和终点
        nodeA.begin(), nodeA.end(),
        // TODO 2：Node B 的起点和终点
        nodeB.begin(), nodeB.end(),
        // TODO 3：输出到 commonRequests
        std::inserter(commonRequests, commonRequests.begin())
    );

    for (const auto& requestId : commonRequests)
    {
        std::cout << "Common Request ID: " << requestId << std::endl;
    }
    std::set_union(
        // TODO 1：Node A 的起点和终点
        nodeA.begin(), nodeA.end(),
        // TODO 2：Node B 的起点和终点
        nodeB.begin(), nodeB.end(),
        // TODO 3：输出到 unionRequests
        std::inserter(unionRequests, unionRequests.begin())
    );
    for (const auto& requestId : unionRequests)
    {
        std::cout << "Union Request ID: " << requestId << std::endl;
    }

	std::set_difference(
		// TODO 1：Node A 的起点和终点
		nodeA.begin(), nodeA.end(),
		// TODO 2：Node B 的起点和终点
		nodeB.begin(), nodeB.end(),
		// TODO 3：输出到 uniqueNodeARequests
		std::inserter(uniqueNodeARequests, uniqueNodeARequests.begin())
	);
    for (const auto& requestId : uniqueNodeARequests)
    {
        std::cout << "Unique to Node A Request ID: " << requestId << std::endl;
    }

	std::set_difference(
		// TODO 1：Node B 的起点和终点
		nodeB.begin(), nodeB.end(),
		// TODO 2：Node A 的起点和终点
		nodeA.begin(), nodeA.end(),
		// TODO 3：输出到 uniqueNodeBRequests
		std::inserter(uniqueNodeBRequests, uniqueNodeBRequests.begin())
	);
	for (const auto& requestId : uniqueNodeBRequests)
	{
		std::cout << "Unique to Node B Request ID: " << requestId << std::endl;
	}
    return 0;
}