#include <functional>
#include <queue>
#include <thread>
#include <vector>

#include "blocking_queue.h"

namespace tp {
class ThreadPool {
private:
    std::vector<std::jthread> workers_;
    BlockingQueue<std::function<void()>> queue_;

    void worker_loop() {
        while (auto task = queue_.wait_and_pop()) {
            (*task)();
        }
    };

public:
    explicit ThreadPool(size_t num_threads = std::thread::hardware_concurrency()) {
        workers_.reserve(num_threads);
        for (size_t i = 0; i < num_threads; ++i) {
            workers_.emplace_back([this] { this->worker_loop(); });
        }
    }

    void submit(std::function<void()>&& task) {
        queue_.push(std::move(task));
    }

    ~ThreadPool() {
        queue_.shutdown();
    }
};
}  // namespace tp
