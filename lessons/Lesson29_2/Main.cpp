#include<iostream>
#include<vector>
#include<string>
#include<string_view>
#include<span>
#include <utility>
#include<algorithm>
#include<cstddef>
#include<functional>

class Request
{
private:
	std::string m_Id;
	std::size_t m_TokenCount;
public:
	Request(std::string id, std::size_t count)
		: m_Id(std::move(id)),
		m_TokenCount(count)
	{
	}

	std::string_view GetId() const
	{
		return m_Id;
	}

	std::size_t GetTokenCount() const
	{
		return m_TokenCount;
	}
};

class InferenceRequest
{
private:
	std::string m_Id;
	std::vector<int> m_Tokens;
public:
	InferenceRequest(std::string id,
		std::vector<int> tokens)
		:m_Id(std::move(id)),m_Tokens(std::move(tokens))
	{ }
	std::string_view GetId() const
	{
		return m_Id;
	}
	std::span<const int> GetTokens() const
	{
		return m_Tokens;
	}
	std::span<int> GetMutableTokens()
	{
		return m_Tokens;
	}
};

void ProcessTokens(std::span<int> tokens)
{
	for (auto& token : tokens)
	{
		token *= 2;
	}
}

int main()
{
	InferenceRequest request(
		"req-001",
		{ 512, 128, 1024, 256, 2048 }
	);

	auto tokens = request.GetMutableTokens();

	std::ranges::sort(tokens);
	
	auto it =std::ranges::find(tokens, 1024);
	if (it != tokens.end())
	{
		std::cout << "Found: " << *it<<'\n';
	}
	
	auto count = std::ranges::count_if(tokens, []
	(int token) {
			return token >= 512;
		});
	std::cout << "Count: " << count << '\n';
	
	for (const auto& token : tokens)
	{
		std::cout << token << " ";
	}
	std::cout << '\n';

	std::vector<Request> requests;

	requests.emplace_back("req-001", 512);
	requests.emplace_back("req-002", 128);
	requests.emplace_back("req-003", 1024);
	requests.emplace_back("req-004", 256);

	std::ranges::sort(requests,std::greater<int>{}, & Request::GetTokenCount);

	for (const auto& request : requests)
	{
		std::cout << request.GetId() << ": "
			<< request.GetTokenCount() << '\n';
	}

	auto it1 = std::ranges::find(requests,
		std::string_view("req-002"),
		&Request::GetId);

	if (it1 != requests.end())
	{
		std::cout << "TokenCount: " << it1->GetTokenCount()<<'\n';
	}

	return 0;
}