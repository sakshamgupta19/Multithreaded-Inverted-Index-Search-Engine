#include "ThreadPool.h"

ThreadPool::ThreadPool(size_t threads) : stop(false), activeTasks(0) {
    for (size_t i = 0; i < threads; ++i) {
        workers.emplace_back([this]() {
            while (true) {
                std::function<void()> task;

                {
                    std::unique_lock<std::mutex> lock(queueMutex);
                    condition.wait(lock, [this]() {
                        return stop || !tasks.empty();
                    });

                    if (stop && tasks.empty())
                        return;

                    task = std::move(tasks.front());
                    tasks.pop();
                }

                task();
            }
        });
    }
}

void ThreadPool::enqueueTask(std::function<void()> task) {
    {
        std::lock_guard<std::mutex> lock(queueMutex);
        tasks.push([this, task]() {
            activeTasks++;
            task();
            activeTasks--;
            finishedCondition.notify_all();
        });
    }
    condition.notify_one();
}

ThreadPool::~ThreadPool() {
    stop = true;
    condition.notify_all();

    for (std::thread &worker : workers) {
        worker.join();
    }
}
void ThreadPool::waitForCompletion() {
    std::unique_lock<std::mutex> lock(queueMutex);
    finishedCondition.wait(lock, [this]() {
        return tasks.empty() && activeTasks == 0;
    });
}