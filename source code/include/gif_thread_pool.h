#ifndef GIF_THREAD_POOL_H
#define GIF_THREAD_POOL_H

#include <thread>
#include <vector>
#include <mutex>
#include <queue>
#include <functional>
#include <condition_variable>
#include <semaphore>

class GifThreadPool{
private:
    std::atomic<bool> run = true;
    std::atomic<int> tasks_count = 0;
    std::mutex mutex;
    std::condition_variable cv_zero_tasks;
    static GifThreadPool* singleton;
    std::counting_semaphore<4096> semaphore{0};
    std::vector<std::thread> threads;
    
    std::queue<std::function<void()>> tasks;

    void thread_function();

public:
    static GifThreadPool* get_singleton();
    GifThreadPool(const int thread_count);
    ~GifThreadPool();

    void add_task(std::function<void()> task);
    void wait_all_tasks();
};


#endif