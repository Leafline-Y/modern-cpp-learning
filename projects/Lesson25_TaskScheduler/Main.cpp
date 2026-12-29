#include<iostream>
#include<mutex>
#include<thread>
#include<string>
#include<atomic>
#include<vector>
#include <utility>
#include <cstddef>
#include<queue>
#include <memory>
#include <chrono>

enum class TaskStatus
{
    WAITING,
    RUNNING,
    COMPLETED,
    FAILED
};

class InferenceTask
{
private:
    // TODO 1：请求 ID
    std::string requestID;
    // TODO 2：Token 数量
    std::vector<int> tokens;
    // TODO 3：原子任务状态，初始为 WAITING
    std::atomic<TaskStatus> status{TaskStatus::WAITING};
public:
    // TODO 4：构造函数
    InferenceTask(std::string re,std::vector<int> to)
        :requestID(std::move(re)),tokens(std::move(to)){}
    // TODO 5：GetId()
    const std::string& GetId() const{ return requestID; }
    // TODO 6：GetTokenCount()
    std::size_t GetTokenCount() const{ return tokens.size(); }
    // TODO 7：TryStart()
    // 使用 CAS 将 WAITING 修改为 RUNNING
    bool TryStart()
    {
        TaskStatus expected = TaskStatus::WAITING;

        return status.compare_exchange_strong(
            expected,
            TaskStatus::RUNNING
        );
    }
    // TODO 8：Complete()
    // 将任务状态修改为 COMPLETED
    bool Complete()
    {
        TaskStatus expected = TaskStatus::RUNNING;

        return status.compare_exchange_strong(
            expected,
            TaskStatus::COMPLETED
        );
    }
};

class TaskScheduler
{
private:
    // TODO 1：任务队列
    // std::queue<std::unique_ptr<InferenceTask>>
    std::queue<std::unique_ptr<InferenceTask>> taskqueue;
    // TODO 2：互斥锁
    // std::mutex
    std::mutex taskmutex;
    std::mutex outputMutex;
    // TODO 3：完成任务计数器
    // std::atomic<std::size_t>
    std::atomic<std::size_t> taskcount{ 0 };
public:
    std::size_t GetCompletedCount() const
    {
        return taskcount.load();
    }
    // TODO 4：SubmitTask()
    void SubmitTask(std::string id, std::vector<int> tokens)
    {
        auto ptr = std::make_unique<InferenceTask>(std::move(id), std::move(tokens));
        std::lock_guard<std::mutex>lock(taskmutex);
        taskqueue.push(std::move(ptr));
    }
    // TODO 5：Worker()
    void Worker()
    {
        while (true)
        {
            std::unique_ptr<InferenceTask> task;

            {
                std::unique_lock<std::mutex> lock(taskmutex);

                // TODO 1：判断队列是否为空
                if (taskqueue.empty())
                {
                    std::cout << "Empty!" << '\n';
                    return;
                }
                // TODO 2：获取队首任务
                task = std::move(taskqueue.front());
                // TODO 3：pop 删除队首
                taskqueue.pop();
            } // 离开作用域，自动释放锁

            // TODO 4：在这里执行推理
            if (task->TryStart())
            {
                {
                    std::lock_guard<std::mutex> lock(outputMutex);
                    std::cout << "Task ID:" << task->GetId() << '\n';
                    std::cout << "Token Count:" << task->GetTokenCount() << '\n';
                }
                
                std::this_thread::sleep_for(
                    std::chrono::milliseconds(100)
                );
            }
            else
            {
                std::cout << "Failed to start task!\n";
                continue;
            }
            if (task->Complete()) taskcount.fetch_add(1);
        }
    }  
};

int main()
{
    TaskScheduler scheduler;
    for (int i = 1; i <= 10; ++i)
    {
        std::string id = "req-" + std::to_string(i);

        std::vector<int> tokens(128, 1);

        scheduler.SubmitTask(id, std::move(tokens));
    }
    std::thread t1(&TaskScheduler::Worker, &scheduler);
    std::thread t2(&TaskScheduler::Worker, &scheduler);
    std::thread t3(&TaskScheduler::Worker, &scheduler);
    t1.join();
    t2.join();
    t3.join();
    std::cout << "Completed tasks: "
        << scheduler.GetCompletedCount()
        << '\n';
    return 0;
}