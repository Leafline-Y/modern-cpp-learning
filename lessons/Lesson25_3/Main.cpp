#include<iostream>
#include<mutex>
#include<atomic>
#include <thread>
std::atomic<int> count{ 0 };
//std::atomic<int> count{ 10 };
//int oldValue = count.fetch_add(5);
//int value = count.load();
//count.store(100);
void Worker()
{
	for (int i = 0; i < 1000000; i++)
	{
		count.fetch_add(1);
	}
}

std::atomic<int>taskStatus{ 0 };
std::atomic<int>taskStatus1{ 0 };
std::atomic<int>successCount{ 0 };

void Tryacquire()
{
	int expected = 0;
	//CAS Compare-And-Swap
	bool flag = taskStatus.compare_exchange_strong(
		expected, 1
	);
	if (flag) std::cout << "Task acquired:" <<taskStatus<<'\n';
	else std::cout << "Task already acquired "<<"Actual-data:" << expected << '\n';
}

void CASLo0p()
{
	int expected = 0;
	while (expected == 0)
	{
		if (taskStatus1.compare_exchange_weak(expected, 1))
		{
			successCount.fetch_add(1);
			return;
		}
	}
	std::cout << "Task already acquired!\n";
}

int main()
{
	std::thread t1(Worker);
	std::thread t2(Worker);
	std::thread t3(Tryacquire);
	std::thread t4(Tryacquire);
	std::thread t5(CASLopp);
	std::thread t6(CASLopp);
	t1.join();
	t2.join();
	t3.join();
	t4.join();
	t5.join();
	t6.join();
	std::cout << "Final count: "
		<< count.load() << '\n';
	std::cout << "Successful acquisitions:" << successCount.load() << '\n';
	std::cout << "Final task status::" << taskStatus1.load() << '\n';
	return 0;
}