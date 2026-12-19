#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <mutex>

std::mutex printMutex;

void worker(int workerId)
{
    {
        std::lock_guard<std::mutex> lock(printMutex);

        std::cout << "Worker " << workerId
                  << " started. Thread ID: "
                  << std::this_thread::get_id()
                  << std::endl;
    }

    std::this_thread::sleep_for(
        std::chrono::seconds(2)
    );

    {
        std::lock_guard<std::mutex> lock(printMutex);

        std::cout << "Worker " << workerId
                  << " completed."
                  << std::endl;
    }
}

int main()
{
    constexpr int THREAD_COUNT = 4;

    std::vector<std::thread> workers;

    std::cout << "Hardware concurrency: "
              << std::thread::hardware_concurrency()
              << std::endl;

    for (int i = 0; i < THREAD_COUNT; ++i)
    {
        workers.emplace_back(worker, i);
    }

    for (auto& thread : workers)
    {
        thread.join();
    }

    std::cout << "All workers completed." << std::endl;

    return 0;
}