#include<iostream>
#include<thread>
#include<atomic>
#include<chrono>
#include<vector>

std::vector<int> tokens;
std::atomic<bool> ready{ false };

void Producer()
{
	std::this_thread::sleep_for(
		std::chrono::seconds(2)
		);
	tokens.resize(1024, 1);
	ready.store(true, std::memory_order_release);
	ready.notify_one();
}

void Consumer()
{
	ready.wait(false, std::memory_order_acquire);
	std::cout << "TokensSize:" << tokens.size() << '\n';
}

int main()
{
	std::jthread t1(Consumer);
	std::jthread t2(Producer);

	return 0;
}