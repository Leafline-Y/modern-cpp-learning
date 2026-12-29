#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <chrono>
#include <atomic>

std::mutex mtx;
std::mutex outmtx;
std::condition_variable cv;
std::queue<int> tasks;
bool stop = false;
std::atomic<int> completed{ 0 };

void Producer()
{
    // TODO 1：加锁
    // TODO 3：释放锁
    // TODO 4：notify_one() 
    for (int i = 1; i <= 5; ++i)
    {
        {
            std::lock_guard<std::mutex> lock(mtx);
            tasks.push(i);
        } 
        cv.notify_one();
    }
    {
        std::lock_guard<std::mutex> lock(mtx);
        stop = true;
    }
    cv.notify_all();
}

void Worker()
{
    int task;
    while (true)
    {
        
        {
            std::unique_lock<std::mutex> lock(mtx);

            // TODO 1：等待任务队列不为空
            cv.wait(lock, [] {
                return !tasks.empty()||stop;
                });
            if (tasks.empty() && stop)
            {
                return;
            }
            // TODO 2：获取队首任务
            task = tasks.front();
            // TODO 3：删除队首任务
            tasks.pop();
        }
        // TODO 4：输出获取到的任务编号
        {
            std::lock_guard<std::mutex> lock(outmtx);
            std::cout << "Worker received task:" << task << '\n';
            
        }
        std::this_thread::sleep_for(
                std::chrono::milliseconds(100)
        );
        completed.fetch_add(1);
    }
}

int main()
{
    std::thread t1(Worker);
    std::thread t2(Worker);
    std::thread t3(Worker);
    Producer();
    t1.join();
    t2.join();
    t3.join();
    std::cout << "Completed tasks: "
        << completed.load() << '\n';
    return 0;
}