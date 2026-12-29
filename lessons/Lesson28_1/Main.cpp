#include<iostream>
#include<thread>
#include<atomic>
#include<chrono>
#include<vector>
#include<mutex>

constexpr int ThreadCount = 4;

std::atomic<int> completed{ 0 };
std::mutex outputMutex;

void Worker(int id)
{
	{
		std::lock_guard<std::mutex>lock(outputMutex);
		std::cout << "WorkerID:" << id << '\n';
	}
	
	std::this_thread::sleep_for(std::chrono::seconds(2));
	completed.fetch_add(1, std::memory_order_relaxed);
	
	std::cout << "Tasked Completed!" << '\n';
}

int main()
{
	{
		std::vector<std::jthread>workers;

		workers.reserve(ThreadCount);

		for (int i = 0; i < ThreadCount; i++)
		{
			workers.emplace_back(Worker, i+1);
		}
	}
	std::cout << "Completed: "
		<< completed.load(std::memory_order_relaxed)
		<< '\n';
}