#pragma once

#include <atomic>
#include <chrono>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>
#include <condition_variable>

#include "task.hpp"

namespace scheduler {

    class Scheduler {

    private:
        uint64_t max_num_tasks_;
        std::queue<task::Task> high_queue_;
        std::queue<task::Task> medium_queue_;
        std::queue<task::Task> low_queue_;
        std::mutex queue_mutex_;
        std::condition_variable cv_;
        size_t num_workers_;
        std::vector<std::thread> workers_;
        std::vector<std::vector<std::vector<uint64_t>>> latencies_;
        std::atomic<uint64_t> tasks_executed_;
        bool shutting_down_;

        void execute_task(size_t worker_id, task::Task &task);

        void create_workers();

        void worker(size_t worker_id);


    public:
        explicit Scheduler(uint64_t max_num_tasks);

        explicit Scheduler(uint64_t max_num_tasks, size_t num_workers);

        void submit_task(task::Task task);

        void start();

        void stop();

        [[nodiscard]] std::vector<std::vector<std::vector<uint64_t>>> get_latencies() const;
    };
} // namespace scheduler

