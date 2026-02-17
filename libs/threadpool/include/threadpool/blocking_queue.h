#include <condition_variable>
#include <mutex>
#include <optional>
#include <queue>
#include <stdexcept>

namespace tp {
template <typename T>
class BlockingQueue {
private:
    std::queue<T> queue_;
    mutable std::mutex mutex_;
    bool is_shutdown_ = false;
    std::condition_variable cond_variable_;

public:
    [[nodiscard]] bool empty() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.empty();
    }

    [[nodiscard]] size_t size() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.size();
    }

    void shutdown() {
        {
            std::unique_lock<std::mutex> lk{mutex_};
            is_shutdown_ = true;
        }
        cond_variable_.notify_all();
    };

    void push(T value) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (is_shutdown_) {
                throw std::runtime_error("Queue is shutdown");
            }
            queue_.push(std::move(value));
        }
        cond_variable_.notify_one();
    };

    [[nodiscard]] std::optional<T> wait_and_pop() {
        std::unique_lock lock(mutex_);

        cond_variable_.wait(lock, [this] { return !queue_.empty() || is_shutdown_; });

        if (!queue_.empty()) {
            std::optional<T> result(std::move(queue_.front()));
            queue_.pop();
            return result;
        }
        return std::nullopt;
    };

    ~BlockingQueue() {
        shutdown();
    };
};
}  // namespace tp
