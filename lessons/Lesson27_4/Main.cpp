#include <iostream>
#include <thread>
#include <mutex>

thread_local int count = 0;
std::mutex mtx;

void Worker()
{
    for (int i = 0; i < 5; ++i)
    {
        ++count;
    }

    std::lock_guard<std::mutex> lock(mtx);

    std::cout << "Thread ID: "
        << std::this_thread::get_id()
        << ", Count: " << count
        << ", Address: " << &count
        << '\n';
}

int main()
{
    std::thread t1(Worker);
    std::thread t2(Worker);
    std::thread t3(Worker);

    t1.join();
    t2.join();
    t3.join();

    std::cout << "Main count: " << count << '\n';

    return 0;
}