#include <iostream>
#include <thread>
#include <mutex>

int count = 0;
std::mutex countMutex;

void Worker()
{
    // TODO 1：创建 unique_lock
    std::unique_lock<std::mutex>lock(countMutex);
    // TODO 2：循环执行 1000000 次 count++
    for (int i = 0; i < 1000000; i++) count++;
    // TODO 3：手动 unlock()
    lock.unlock();
}

int main()
{
    std::thread t1(Worker);
    std::thread t2(Worker);

    t1.join();
    t2.join();

    std::cout << "Final count: " << count << '\n';

    return 0;
}