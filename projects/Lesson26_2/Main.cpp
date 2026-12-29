#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <vector>
#include <functional>
#include <memory>
#include <future>
#include <chrono>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <tuple>
#include <string>
#include <atomic>

int Calculate()
{
    return 100 + 200;
}

class ThreadPool
{
private:

    // TODO 1：Worker 线程容器
    std::vector<std::thread> workers;
    // TODO 2：任务队列
    std::queue<std::function<void()>> tasksqueue;
    // TODO 3：互斥锁
    std::mutex mtx;
    // TODO 4：条件变量
    std::condition_variable cv;
    // TODO 5：停止标志
    bool stop = false;
    std::mutex shutdownMtx;
    void Worker()
    {
        while (true)
        {
            // TODO 1：声明局部任务
            std::function<void()> task;

            {
                std::unique_lock<std::mutex> lock(mtx);

                // TODO 2：等待任务或停止信号
                cv.wait(lock, [this] {
                    return !tasksqueue.empty() || stop;
                    });
                // TODO 3：判断是否应该退出
                if (tasksqueue.empty() && stop) return;
                // TODO 4：取出队首任务
                task = std::move(tasksqueue.front());
                // TODO 5：删除队首任务
                tasksqueue.pop();
            }
            // TODO 6：执行任务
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
    ThreadPool& operator=(const ThreadPool&) = delete;
    // TODO 6：构造函数
    // 构造函数
    explicit ThreadPool(int n)
    {
        if (n <= 0)
        {
            throw std::invalid_argument("Thread count must be positive");
        }

        workers.reserve(n);

        try
        {
            for (int i = 0; i < n; ++i)
            {
                workers.emplace_back([this] {
                    Worker();
                    });
            }
        }
        catch (...)
        {
            // 1. 设置停止标志
            {
                std::lock_guard<std::mutex> lock(mtx);
                stop = true;
            }
            // 2. 唤醒所有已经创建的 Worker
            cv.notify_all();
            // 3. 等待所有 Worker 退出
            for (auto& worker : workers)
            {
                if (worker.joinable())
                {
                    worker.join();
                }
            }
            // 4. 重新抛出原始异常
            throw;
        }
    }
    
    template<typename F, typename... Args>
    auto Enqueue(F&& f, Args&&... args)
        -> std::future<std::invoke_result_t<std::decay_t<F>&,std::decay_t<Args>&&...>>
    {
        // TODO 1：推导任务返回类型
        using ReturnType = std::invoke_result_t<std::decay_t<F>&,std::decay_t<Args>&&...>;

        // TODO 2：绑定函数和参数
        auto boundTask =
            [func = std::forward<F>(f),argsTuple = std::make_tuple(std::forward<Args>(args)...)]() mutable
            -> ReturnType
            {
                return std::apply(func, std::move(argsTuple));
            };

        // TODO 3：创建 packaged_task
        auto task = std::make_shared<
            std::packaged_task<ReturnType()>
        >(std::move(boundTask));

        // TODO 4：获取 future
        std::future<ReturnType> result = task->get_future();

        // TODO 5：将任务提交到队列
        {
            std::lock_guard<std::mutex> lock(mtx);

            if (stop)
            {
                throw std::runtime_error("ThreadPool has stopped");
            }

            tasksqueue.emplace([task] {
                (*task)();
                });
        }

        // TODO 6：唤醒 Worker
        cv.notify_one();

        // TODO 7：返回 future
        return result;
    }
    // TODO 9：析构函数
    void Shutdown()
    {
        std::lock_guard<std::mutex> shutdownLock(shutdownMtx);

        {
            std::lock_guard<std::mutex> lock(mtx);
            stop = true;
        }

        cv.notify_all();

        for (auto& worker : workers)
        {
            if (worker.joinable())
            {
                worker.join();
            }
        }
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

double Multiply(double a, double b)
{
    return a * b;
}

std::string GetMessage()
{
    return "Inference Completed";
}

int main()
{
    ThreadPool pool(3);

    // 测试1：Lambda，返回 int
    auto r1 = pool.Enqueue([] {
        return 100 + 200;
        });

    // 测试2：普通函数，传入两个参数
    auto r2 = pool.Enqueue(Add, 10, 20);

    // 测试3：返回 double
    auto r3 = pool.Enqueue(Multiply, 3.0, 5.0);

    // 测试4：返回 string
    auto r4 = pool.Enqueue(GetMessage);

    // 测试5：void 类型任务
    auto r5 = pool.Enqueue([] {
        std::cout << "Void task running!\n";
        });

    // 测试6：移动独占资源
    auto r6 = pool.Enqueue(
        [](std::unique_ptr<int> ptr) {
            return *ptr;
        },
        std::make_unique<int>(42)
    );

    // 获取结果
    std::cout << "Test 1: " << r1.get() << '\n';
    std::cout << "Test 2: " << r2.get() << '\n';
    std::cout << "Test 3: " << r3.get() << '\n';
    std::cout << "Test 4: " << r4.get() << '\n';

    r5.get();

    std::cout << "Test 6: " << r6.get() << '\n';

    // 测试7：异常传递
    auto r7 = pool.Enqueue([]() -> int {
        throw std::runtime_error("Inference failed!");
        });

    try
    {
        r7.get();
    }
    catch (const std::exception& e)
    {
        std::cout << "Test 7: " << e.what() << '\n';
    }
    pool.Shutdown();

    ThreadPool pool1(4);

    std::atomic<int> completed{ 0 };

    constexpr int producerCount = 4;
    constexpr int tasksPerProducer = 250;

    std::vector<std::thread> producers;

    for (int i = 0; i < producerCount; ++i)
    {
        producers.emplace_back([&pool1, &completed]()
            {
                for (int j = 0; j < tasksPerProducer; ++j)
                {
                    pool1.Enqueue([&completed]()
                        {
                            completed.fetch_add(1);
                        });
                }
            });
    }

    // 等待所有生产者提交完成
    for (auto& producer : producers)
    {
        producer.join();
    }

    // 关闭线程池
    pool1.Shutdown();

    std::cout << "Completed tasks: "
        << completed.load() << '\n';
    try
    {
        pool1.Enqueue([] {
            std::cout << "New task\n";
            });
    }
    catch (const std::runtime_error& e)
    {
        std::cout << "Rejected: " << e.what() << '\n';
    }
    return 0;
}