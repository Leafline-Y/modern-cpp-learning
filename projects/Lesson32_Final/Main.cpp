#include <iostream>
#include <memory_resource>
#include <vector>
#include <string>
#include <string_view>
#include <cstddef>
#include <array>
#include<optional>

class InferenceRequest
{
private:
    // TODO 1：使用 std::pmr::string 保存请求 ID
    std::pmr::string requestId;
    // TODO 2：使用 std::pmr::vector<int> 保存 Tokens
    std::pmr::vector<int>requestTokens;
public:
    InferenceRequest(
        std::string_view id,
        std::size_t tokenCount,
        std::pmr::memory_resource* resource)
        : requestId(id, resource),
        requestTokens(tokenCount, 1, resource)
    {
    }

    // TODO 4：实现 GetId()
    // 返回 std::string_view
    std::string_view GetId() const
    {
        return requestId;
    }
    // TODO 5：实现 GetTokenCount()
    std::size_t GetTokenCount() const
    {
        return requestTokens.size();
    }
};

class InferenceBatch
{
private:
    alignas(std::max_align_t)
        std::array<std::byte, 8192> m_Buffer{};

    std::pmr::monotonic_buffer_resource m_Arena;

    std::optional<std::pmr::vector<InferenceRequest>> m_Requests;

public:
    InferenceBatch(const InferenceBatch&) = delete;

    InferenceBatch& operator=(
        const InferenceBatch&) = delete;

    explicit InferenceBatch(std::size_t expectedRequests)
        // TODO 1：使用初始化列表初始化 m_Arena
        // 使用 m_Buffer.data() 和 m_Buffer.size()
        :m_Arena(m_Buffer.data(), m_Buffer.size())
        // TODO 2：让 m_Requests 使用 m_Arena
        , m_Requests(std::in_place,&m_Arena)
    {
        // TODO 3：使用 reserve() 提前分配请求容量
        m_Requests->reserve(expectedRequests);
    }

    void AddRequest(
        std::string_view id,
        std::size_t tokenCount)
    {
        // TODO 4：使用 emplace_back 构造 InferenceRequest
        // 注意构造函数需要三个参数
        m_Requests.value().emplace_back(id,tokenCount,&m_Arena);
    }

    void Reset(std::size_t expectedRequests)
    {
        // TODO 1：销毁旧的 vector
        m_Requests.reset();
        // TODO 2：释放 Arena 内存
        m_Arena.release();
        // TODO 3：重新构造 vector，并指定 Arena
        m_Requests.emplace(&m_Arena);
        // TODO 4：reserve 新批次的请求容量
        m_Requests->reserve(expectedRequests);
    }

    std::size_t Size() const
    {
        // TODO 5：返回请求数量
        return m_Requests.value().size();
    }

    std::size_t GetTotalTokens() const
    {
        std::size_t total = 0;

        for (const auto& request : *m_Requests)
        {
            total += request.GetTokenCount();
        }
        return total;
    }
};

int main()
{
    InferenceBatch batch(10);

    batch.AddRequest("req-001", 128);
    batch.AddRequest("req-002", 256);

    std::cout << "Batch 1: "
        << batch.Size() << ", "
        << batch.GetTotalTokens() << '\n';

    batch.Reset(10);

    std::cout << "After reset: "
        << batch.Size() << ", "
        << batch.GetTotalTokens() << '\n';

    batch.AddRequest("req-003", 512);
    batch.AddRequest("req-004", 1024);

    std::cout << "Batch 2: "
        << batch.Size() << ", "
        << batch.GetTotalTokens() << '\n';

    return 0;
}