#include<iostream>
#include<thread>
#include<semaphore>
#include<chrono>
#include<vector>
#include<atomic>
#include<mutex>
#include<array>
#include<latch>
#include<barrier>

constexpr int ThreadCount = 4;
constexpr int PhaseCount = 3;
std::array<int, ThreadCount> results{};
std::array<int, PhaseCount> phaseTotals{};
int completedPhases = 0;
std::latch done(ThreadCount);
std::counting_semaphore<2> sem(2);
std::atomic<int> active{ 0 };
std::mutex outputMutex;

std::barrier syncPoint(ThreadCount,[]()noexcept
	{
		int total = 0;
		for (int i = 0; i < ThreadCount; i++)
			total += results[i];
		phaseTotals[completedPhases++] = total;
	});

class SemaphoreGuard
{
private:
	std::counting_semaphore<2>& m_Sem;

public:
	explicit SemaphoreGuard(
		std::counting_semaphore<2>& sem)
		: m_Sem(sem)
	{
		m_Sem.acquire();
	}

	~SemaphoreGuard()
	{
		m_Sem.release();
	}

	SemaphoreGuard(const SemaphoreGuard&) = delete;
	SemaphoreGuard& operator=(const SemaphoreGuard&) = delete;
};


void Worker(int id)
{
	SemaphoreGuard guard(sem);
	active.fetch_add(1, std::memory_order_relaxed);

	{
		std::lock_guard<std::mutex>lock(outputMutex);

		std::cout << "WorkerID: " << id
			<< " ActiveCount: "
			<< active.load(std::memory_order_relaxed)
			<< '\n';
	}
	std::this_thread::sleep_for(
		std::chrono::seconds(1)
	);
	active.fetch_sub(1, std::memory_order_relaxed);
}

void Worker1(int id)
{
	
	std::this_thread::sleep_for(
		std::chrono::milliseconds(500)
	);
	
	results[id] = (id + 1) * 128;
	
	
	done.arrive_and_wait();
}

void Worker3(int id)
{
	for (int phase = 1; phase <= PhaseCount; ++phase)
	{
		
		std::this_thread::sleep_for(
			std::chrono::milliseconds(id * 200)
		);
		results[id - 1] = id * 128 * phase;
		{
			std::lock_guard<std::mutex>lock(outputMutex);
			std::cout << "WorkerID: " << id <<
				" Completed phase: " << phase
				<< '\n';
		}
		syncPoint.arrive_and_wait();
	}
}

int main()
{
	{
		{
			std::vector<std::jthread> workers;

			for (int i=0;i<6;i++)
			{
				workers.emplace_back(Worker, i+1);
			}

		}

		std::cout << "OneAll tasks completed!\n";
	}
	
	{
		{
			std::vector<std::jthread> workers;
			for (int i = 0; i < ThreadCount; i++)
			{
				workers.emplace_back(Worker1, i);
			}
		}
		int tokens = 0;
		for (int i = 0; i < results.size(); i++)
			tokens += results[i];
		std::cout << "Tokens: " << tokens << '\n';
	}

	{
		{
			std::vector<std::jthread> workers;

			for (int i = 1; i <= ThreadCount; i++)
			{
				workers.emplace_back(Worker3, i);
			}
			
		}

		std::cout << "All phases completed!\n";
		for (int i = 1; i <= 3; i++)
		{
			std::cout << "Phase " << i << " :" << phaseTotals[i - 1] << '\n';
		}
	}

	return 0;
}