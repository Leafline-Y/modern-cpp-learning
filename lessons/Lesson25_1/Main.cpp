#include <iostream>
#include <thread>
#include <mutex>
int count = 0;
std::mutex countMutex;
void ProcessRequest(int id)
{

    std::cout << id << '\n';
}

void Worker()
{
    for (int i = 0; i < 1000000; ++i)
    {
        std::lock_guard<std::mutex> lock(countMutex);
        //countMutex.lock();
        count++;
        //countMutex.unlock();
    }
}

int main()
{

    std::thread t1(ProcessRequest,1001);
    std::thread t2(ProcessRequest, 1002);
    std::thread t3(Worker);
    std::thread t4(Worker);
    t1.join();
    t2.join();
    t3.join();
    t4.join();
    std::cout << "Final count: " << count << '\n';
    std::cout << "All requests completed!\n";

    return 0;
}