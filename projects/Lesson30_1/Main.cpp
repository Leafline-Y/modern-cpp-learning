#include <iostream>
#include <coroutine>
#include <exception>
#include <utility>
#include <queue>

class StreamStats
{
public:
    std::size_t totalTokens = 0;
    std::size_t completedRequests = 0;
};

class Generator
{
public:
    class promise_type
    {
    public:
        int currentValue = 0;

        Generator get_return_object()
        {
            return Generator{
                std::coroutine_handle<promise_type>
                    ::from_promise(*this)
            };
        }

        std::suspend_always initial_suspend() noexcept
        {
            return {};
        }

        std::suspend_always final_suspend() noexcept
        {
            return {};
        }

        std::suspend_always yield_value(int value)
        {
            currentValue = value;
            return{};
        }

        void return_void()
        {
        }

        void unhandled_exception()
        {
            std::terminate();
        }
    };

    using Handle = std::coroutine_handle<promise_type>;

private:
    Handle m_Handle;

public:
    explicit Generator(Handle handle)
        : m_Handle(handle)
    {
    }

    Generator(const Generator&) = delete;
    Generator& operator=(const Generator&) = delete;

    Generator(Generator&& other) noexcept
        : m_Handle(std::exchange(other.m_Handle, Handle{}))
    {
    }

    ~Generator()
    {
        if (m_Handle)
        {
            m_Handle.destroy();
        }
    }

    bool Next()
    {
        if (!m_Handle || m_Handle.done())
        {
            return false;
        }

        m_Handle.resume();

        return !m_Handle.done();
    }

    int Current() const
    {
        return m_Handle.promise().currentValue;
    }
};

class Task
{
public:
    class promise_type
    {
    public:
        Task get_return_object()
        {
            std::cout << "Get Return Object!\n";
            return Task{
                std::coroutine_handle<promise_type>
                    ::from_promise(*this)
            };
        }

        std::suspend_always initial_suspend() noexcept
        {
            std::cout << "Initial Suspend!\n";
            return {};
        }

        std::suspend_always final_suspend() noexcept
        {
            std::cout << "Final Suspend!\n";
            return {};
        }

        void return_void()
        {
            std::cout << "Return Void!\n";
        }

        void unhandled_exception()
        {
            std::terminate();
        }
        promise_type()
        {
            std::cout << "Promise Constructed!\n";
        }

        ~promise_type()
        {
            std::cout << "Promise Destroyed!\n";
        }
    };

    using Handle = std::coroutine_handle<promise_type>;

private:
    Handle m_Handle;

public:
    explicit Task(Handle handle)
        : m_Handle(handle)
    {
    }

    Task(const Task&) = delete;
    Task& operator=(const Task&) = delete;

    Task(Task&& other) noexcept
        : m_Handle(std::exchange(other.m_Handle, Handle{}))
    {
    }

    Handle GetHandle() const noexcept
    {
        return m_Handle;
    }

    ~Task()
    {
        if (m_Handle)
        {
            m_Handle.destroy();
        }
    }

    void Resume()
    {
        if (m_Handle && !m_Handle.done())
        {
            m_Handle.resume();
        }
    }
};

class TokenAwaiter
{
public:
    bool await_ready() const
    {
        std::cout << "await_ready()\n";
        return false;
    }

    void await_suspend(
        std::coroutine_handle<> handle) const
    {
        std::cout << "await_suspend()\n";
    }

    int await_resume() const
    {
        std::cout << "await_resume()\n";
        return 128;
    }
};

class Scheduler
{
private:
    std::queue<std::coroutine_handle<>> m_ReadyQueue;

public:
    void Schedule(std::coroutine_handle<> handle)
    {
        m_ReadyQueue.push(handle);
    }

    void Run()
    {
        while (!m_ReadyQueue.empty())
        {
            auto currentHandle = m_ReadyQueue.front();

            m_ReadyQueue.pop();

            if (currentHandle && !currentHandle.done())
                currentHandle.resume();
        }
    }
};

class YieldAwaiter
{
private:
    Scheduler& m_Scheduler;

public:
    explicit YieldAwaiter(Scheduler& scheduler)
        : m_Scheduler(scheduler)
    {
    }

    bool await_ready() const
    {
        return false;
    }

    void await_suspend(std::coroutine_handle<> handle)
    {
        m_Scheduler.Schedule(handle);
    }

    void await_resume() const
    {
    }
};

Task AwaitTest()
{
    std::cout << "Task started!\n";

    int tokens = co_await TokenAwaiter{};

    std::cout << "Token Count: " << tokens << '\n';

    co_return;
}

Task Work()
{
    std::cout << "Step 1\n";

    co_await std::suspend_always{};

    std::cout << "Step 2\n";

    co_return;
}

Generator GenerateTokens()
{
    co_yield 101;
    co_yield 205;
    co_yield 307;
}

Generator Range(int start, int end)
{
    for (int i = start; i < end; i++)
    {
        co_yield i;
    }
}

Task ProcessRequest(Scheduler& scheduler, int id)
{
    std::cout << "Request " << id
        << ": Step 1\n";

    co_await YieldAwaiter{ scheduler };

    std::cout << "Request " << id
        << ": Step 2\n";

    co_return;
}

Task StreamRequest(
    Scheduler& scheduler,
    StreamStats& stats,
    int requestId,
    int start,
    int end)
{
    auto generator = Range(start, end);

    while (generator.Next())
    {
        std::cout << "Request ID: " << requestId
            << " Token: " << generator.Current()
            << '\n';

        ++stats.totalTokens;

        co_await YieldAwaiter{ scheduler };
    }

    ++stats.completedRequests;

    std::cout << "Request " << requestId
        << " Completed!\n";

    co_return;
}

int main()
{
    {
           Task task = Work();

        std::cout << "Task created!\n";

        task.Resume();

        std::cout << "Main running!\n";

        task.Resume();

        std::cout << "All completed!\n";
    }
    std::cout << '\n';
    {
        auto generator = Range(1,6);

        while (generator.Next())
        {
            std::cout << "Token: "
                << generator.Current()
                << '\n';
        }

        std::cout << "Generation completed!\n";
    }
    std::cout << '\n';
    {
        auto task = AwaitTest();

        std::cout << "First Resume\n";
        task.Resume();

        std::cout << "Main running!\n";

        std::cout << "Second Resume\n";
        task.Resume();
    }
    std::cout << '\n';
    {
        Scheduler scheduler;

        auto task1 = ProcessRequest(scheduler, 1001);
        auto task2 = ProcessRequest(scheduler, 1002);

        scheduler.Schedule(task1.GetHandle());
        scheduler.Schedule(task2.GetHandle());

        scheduler.Run();
    }
    std::cout << '\n';
    {
        Scheduler scheduler;
        StreamStats stats;

        auto task1 = StreamRequest(
            scheduler, stats, 1001, 101, 104
        );

        auto task2 = StreamRequest(
            scheduler, stats, 1002, 201, 203
        );

        scheduler.Schedule(task1.GetHandle());
        scheduler.Schedule(task2.GetHandle());

        scheduler.Run();

        std::cout << "Total Tokens: "
            << stats.totalTokens << '\n';

        std::cout << "Completed Requests: "
            << stats.completedRequests << '\n';
    }
    std::cout << '\n';
    return 0;
}