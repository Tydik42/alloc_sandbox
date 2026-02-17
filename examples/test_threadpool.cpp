#include <iostream>
#include <thread>
#include <threadpool/thread_pool.h>

int main() {
    tp::ThreadPool pool(4);

    for (int i = 0; i < 100; ++i) {
        pool.submit([i]() {
            std::cout << "Task " << i << " on thread " << std::this_thread::get_id() << "\n";
        });
    }

    return 0;
}
