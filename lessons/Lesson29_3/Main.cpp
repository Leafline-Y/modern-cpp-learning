#include<iostream>
#include<vector>
#include<ranges>

int main()
{
	std::vector<int> tokens = {
		128,64,512,256,1024,2048,32
	};

	auto numbers = tokens | std::views::filter([](int n) {
		return n >= 256;
		}) | std::views::take(3)
			| std::views::transform([](int n)
				{
					return n * 2;
				});
	for (const auto& number : numbers)
	{
		std::cout << number << " ";
	}
	std::cout << '\n';

	auto numbers1 = tokens | std::views::drop(2)
		| std::views::reverse;
	for (const auto& number : numbers1)
	{
		std::cout << number << " ";
	}
	std::cout << '\n';

	auto numbers2 = std::views::iota(1, 11) |
		std::views::transform([](int n)
			{
				return n * n;
			});
	for (const auto& number : numbers2)
	{
		std::cout << number << " ";
	}
	std::cout << '\n';

	return 0;
}