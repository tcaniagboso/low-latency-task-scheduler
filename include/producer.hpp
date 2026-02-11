#pragma once

#include <atomic>
#include <thread>
#include <vector>

#include "scheduler.hpp"
#include "task.hpp"

namespace producer {

    class Producer {

    private:
        scheduler::Scheduler &scheduler_;
        uint64_t max_num_tasks_;
        std::atomic<uint64_t> tasks_created_;
        size_t num_high_prod_;
        size_t num_med_prod_;
        size_t num_low_prod_;
        std::vector<std::thread> high_producers_;
        std::vector<std::thread> medium_producers_;
        std::vector<std::thread> low_producers_;

        void create_high_producers();

        void create_medium_producers();

        void create_low_producers();

        void high_worker();

        void medium_worker();

        void low_worker();

    public:
        explicit Producer(scheduler::Scheduler &scheduler, uint64_t max_num_tasks);

        explicit Producer(scheduler::Scheduler &scheduler, uint64_t max_num_tasks, size_t num_high_prod,
                          size_t num_med_prod, size_t num_low_prod);

        void start();

        void stop();
    };
} // namespace producer