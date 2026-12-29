#include<iostream>
#include<string>
#include<string_view>
#include<span>
#include<vector>
#include<array>

std::string_view GetRequestId(std::string_view request)
{
	auto pos = request.find(':');
	if (pos == std::string_view::npos)
	{
		return "";
	}
	return request.substr(0, pos);
}

std::string_view GetTokenText(std::string_view request)
{

	auto pos = request.find(':');
	if (pos == std::string_view::npos)
	{
		return "";
	}
	
	return request.substr(pos+1);
}

void PrintTokens(std::span<const int> tokens)
{
	for (auto token : tokens)
	{
		std::cout << token << " ";
	}
	std::cout << '\n';
}

void DoubleTokens(std::span<int> tokens)
{
	for (auto &token : tokens)
	{
		token *= 2;
	}
}

int SumTokens(std::span<const int> tokens)
{
	int total = 0;
	for (int i = 0; i < tokens.size(); i++)
	{
		total += tokens[i];
	}
	return total;
}

int main()
{
	std::string request = "req-001:128";

	std::cout << "Request ID: "
		<< GetRequestId(request) << '\n';

	std::cout << "Token Text: "
		<< GetTokenText(request) << '\n';

	std::string text = "Hello World";

	std::string_view view(text);

	view = view.substr(0, 5);

	std::cout << view << '\n';
	std::cout << view.data() << '\n';

	std::vector<int> v = { 128, 256, 512 };
	std::array<int, 3> arr = { 10, 20, 30 };
	int data1[] = { 1, 2, 3 };

	PrintTokens(v);
	PrintTokens(arr);
	PrintTokens(data1);

	DoubleTokens(v);
	PrintTokens(v);

	std::cout << "Sum: " << SumTokens(v) << '\n';

	int data[] = { 10, 20, 30, 40 };

	std::span<int> s1 = data;
	std::span<int, 4> s2 = data;

	std::cout << sizeof(s1) << '\n';
	std::cout << sizeof(s2) << '\n';

	std::cout << s1.size() << '\n';
	std::cout << s2.size() << '\n';

	return 0;
}