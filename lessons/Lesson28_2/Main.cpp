#include <iostream>
#include <thread>
#include <stop_token>
#include <chrono>
#include <vector>
#include <mutex>

std::mutex outputMutex;

void Worker(std::stop_token token, int id)
{
    
    while (!token.stop_requested())
    {
        std::this_thread::sleep_for(
            std::chrono::milliseconds(500)
            );
    }
    
    {
        std::lock_guard<std::mutex> lock(outputMutex);

        std::cout << "WorkerID:" << id
            << " Stopped!" << '\n';
    }
   
}

int main()
{
    std::stop_source source;

    std::vector<std::thread> workers;

    
    for (int i = 0; i < 3; i++)
    {
        workers.emplace_back(Worker, source.get_token(), i);
    }
    
    std::this_thread::sleep_for(
        std::chrono::seconds(3)
    );
    
    source.request_stop();
    for (auto &work : workers)
    {
        work.join();
    }

    //Step2.3
    {
        std::stop_source source;
        auto token = source.get_token();

        
        
        std::cout << "Main ID: "
            << std::this_thread::get_id() << '\n';

        std::stop_callback callback(token, [] {
            std::cout << "Callback ID: "
                << std::this_thread::get_id() << '\n';
            });

        std::thread t([&source] {
            std::cout << "Worker ID: "
                << std::this_thread::get_id() << '\n';

            source.request_stop();
            });

        t.join();

    }

    return 0;
}