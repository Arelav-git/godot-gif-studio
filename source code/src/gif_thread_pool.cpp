#include "gif_thread_pool.h"
#include <iostream>

GifThreadPool* GifThreadPool::singleton = nullptr;

void GifThreadPool::wait_all_tasks() {
    std::unique_lock<std::mutex> lock(mutex);
    cv_zero_tasks.wait(lock, [this]() { 
        return tasks_count == 0; 
    });
}

void GifThreadPool::thread_function(){
    for (;;) {
        semaphore.acquire();
        if (!run) {
            break;
        }
        std::function<void()> task;
        {
            std::lock_guard<std::mutex> lock(mutex);
            if (tasks.empty()) {continue;}
            task = std::move(tasks.front());
            tasks.pop();
        }
        if (!task) {continue;}
        task();
        std::lock_guard<std::mutex> lock(mutex);
        tasks_count--;
        if (tasks_count == 0){
            cv_zero_tasks.notify_all();
        }
    }
    cv_zero_tasks.notify_all();
}

void GifThreadPool::add_task(std::function<void()> task){
    {
        std::lock_guard<std::mutex> lock(mutex);
        tasks.push(std::move(task));
        tasks_count++;
    }
    semaphore.release();
}

GifThreadPool::GifThreadPool(const int thread_count){
    singleton = this;
    threads.reserve(thread_count);
    for (int i = 0; i < thread_count; i++){
        threads.emplace_back(&GifThreadPool::thread_function, this);
    }
}

GifThreadPool::~GifThreadPool(){
    run = false;
    semaphore.release(threads.size());
    for (auto& thread : threads){
        thread.join();
    }
}

GifThreadPool* GifThreadPool::get_singleton(){
    if (singleton == nullptr) [[unlikely]] {
        std::cout << "singleton == nullptr" << std::endl;
    }
    return singleton;
}

