#include<iostream>
#include<string>
#include<vector>
#include<utility>

class InferenceRequest
{
private:
	std::string m_requestID;
	std::vector<int> m_tokens;
	static inline std::size_t moveCount = 0;
public:
	// 构造函数
	InferenceRequest(std::string reqID, std::vector<int> mtokens)
		:m_requestID(std::move(reqID)), m_tokens(std::move(mtokens)) {}
	// 拷贝构造
	InferenceRequest(const InferenceRequest& other)
	    :m_requestID(other.m_requestID), m_tokens(other.m_tokens) {
		std::cout << "Request Copy Constructor" << '\n';
	}

	// 移动构造 noexcept
	InferenceRequest(InferenceRequest&& other) noexcept
		:m_requestID(std::move(other.m_requestID)), m_tokens(std::move(other.m_tokens)) {
		std::cout << "Request Move Constructor" << '\n';
		++moveCount;
	}
	const std::string& GetId() const
	{
		return m_requestID;
	}

	std::size_t GetTokenCount() const
	{
		return m_tokens.size();
	}

	static std::size_t GetMoveCount()
	{
		return moveCount;
	}
};

class RequestManager
{
private:
	std::vector<InferenceRequest> m_Requests;

public:
	void Submit(InferenceRequest&& request)
	{
		m_Requests.push_back(std::move(request));
	}
	std::size_t Size() const
	{
		return m_Requests.size();
	}
	void Reverse(int num)
	{
		m_Requests.reserve(num);
	}
};


int main()
{
	RequestManager manager;
	manager.Reverse(1000);
	for (std::size_t i = 0; i < 1000; ++i)
	{
		// TODO 1：生成 Request ID
		// 例如 req-001、req-002
		std::string re = "req-" + std::to_string(i);
		// TODO 2：创建包含 128 个 Token 的 vector
		std::vector<int> token(128, 1);
		// TODO 3：创建 InferenceRequest
		InferenceRequest r(std::move(re), std::move(token));
		// TODO 4：移动提交到 manager
		manager.Submit(std::move(r));
	}

	std::cout << "Total requests: "
		<< manager.Size() << '\n';

	std::cout << "Total move constructions: "
		<< InferenceRequest::GetMoveCount() << '\n';

	return 0;
}