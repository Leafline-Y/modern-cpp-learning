#include<iostream>
#include<thread>
#include<stop_token>
#include<mutex>
#include<condition_variable>
#include<queue>
#include<vector>
#include<functional>
#include<future>
#include<utility>
#include<stdexcept>
#include <type_traits>

class ThreadPool
{
private:
	std::queue<std::function<void()>> tasks;

	std::mutex mtx;

	std::condition_variable_any cv;

	bool closed = false;

	std::mutex shutdownMtx;

	std::vector<std::jthread>workers;

	void Worker(std::stop_token token)
	{
		while (true)
		{
			std::function<void()> task;
			{
				std::unique_lock<std::mutex> lock(mtx);
				
				cv.wait(lock, token, [this] {
					return !tasks.empty() || closed;
					});
				if (tasks.empty())
				{
					return;
				}
				task = std::move(tasks.front());
				tasks.pop();
			}

			try
			{
				task();
			}
			catch (const std::exception& e)
			{
				std::cerr << "Task error: "
					<< e.what() << '\n';
			}
			catch (...)
			{
				std::cerr << "Unknown task exception!\n";
			}
		}
	}
public:
	ThreadPool(const ThreadPool&) = delete;
	ThreadPool& operator = (const ThreadPool&) = delete;

	explicit ThreadPool(std::size_t n)
	{
		if (n == 0)
		{
			throw std::invalid_argument(
				"Thread count must be positive"
			);
		}
		workers.reserve(n);
		for (std::size_t i = 0; i < n; ++i)
		{
			workers.emplace_back([this](std::stop_token token) {
				Worker(token);
				});
		}
	}

	// TODO：泛型 Enqueue()
	template<typename F, typename...Args>
	auto Enqueue(F&& f, Args&&... args)
	{
		using ReturnType = std::invoke_result_t<
			std::decay_t<F>&,
			std::decay_t<Args>&&...
		>;
		auto boundTask =
			[func = std::forward<F>(f),
			...params = std::forward<Args>(args)]() mutable
			->ReturnType
			{
				return std::invoke(
					func,
					std::move(params)...
				);
			};
		auto task = std::make_shared<
			std::packaged_task<ReturnType()>
		>(std::move(boundTask));

		std::future<ReturnType> result = task->get_future();

		{
			std::lock_guard<std::mutex> lock(mtx);

			if (closed)
			{
				throw std::runtime_error("ThreadPool has stopped");
			}

			tasks.emplace([task] {
				(*task)();
				});
			
		}
		cv.notify_one();
		return result;
	}
	void Shutdown()
	{
		std::lock_guard<std::mutex> shutdownLock(shutdownMtx);

		{
			std::lock_guard<std::mutex> lock(mtx);

			closed = true;
		}

		
		for (auto& worker : workers)
		{
			worker.request_stop();
		}
		
		cv.notify_all();
		workers.clear();
	}

	~ThreadPool()
	{
		Shutdown();
	}
};

int Add(int a, int b)
{
	return a + b;
}

int main()
{
	ThreadPool pool(4);

	// 测试 1：普通函数
	auto r1 = pool.Enqueue(Add, 10, 20);

	// 测试 2：移动独占资源
	auto r2 = pool.Enqueue(
		[](std::unique_ptr<int> ptr) {
			return *ptr;
		},
		std::make_unique<int>(100)
	);

	// 测试 3：void 类型任务
	auto r3 = pool.Enqueue([] {
		// 执行无返回值任务
		});

	// 测试 4：异常传递
	auto r4 = pool.Enqueue([]() -> int {
		throw std::runtime_error("Inference failed!");
		});

	// 测试 5：批量提交任务
	std::vector<std::future<int>> results;

	for (int i = 1; i <= 100; ++i)
	{
		results.emplace_back(
			pool.Enqueue([](int value) {
				return value;
				}, i)
		);
	}

	// 在获取结果前关闭线程池
	pool.Shutdown();

	std::cout << "Test 1: " << r1.get() << '\n';
	std::cout << "Test 2: " << r2.get() << '\n';

	r3.get();
	std::cout << "Test 3: Completed\n";

	try
	{
		r4.get();
	}
	catch (const std::exception& e)
	{
		std::cout << "Test 4: " << e.what() << '\n';
	}

	int total = 0;

	for (auto& result : results)
	{
		total += result.get();
	}

	std::cout << "Test 5: " << total << '\n';

	// 测试 6：关闭后拒绝新任务
	try
	{
		pool.Enqueue([] {});
	}
	catch (const std::exception& e)
	{
		std::cout << "Test 6: " << e.what() << '\n';
	}

	// 测试 7：重复关闭
	pool.Shutdown();

	std::cout << "Test 7: Completed\n";

	return 0;
}