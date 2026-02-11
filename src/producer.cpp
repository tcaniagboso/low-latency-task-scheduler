#include "../include/producer.hpp"

namespace producer {

    Producer::Producer(scheduler::Scheduler &scheduler, uint64_t max_num_tasks)
            : scheduler_{scheduler},
              max_num_tasks_{max_num_tasks},
              tasks_created_{0},
              num_high_prod_{3},
              num_med_prod_{2},
              num_low_prod_{1},
              high_producers_{},
              medium_producers_{},
              low_producers_{} {

        high_producers_.reserve(num_high_prod_);
        medium_producers_.reserve(num_med_prod_);
        low_producers_.reserve(num_low_prod_);
    }

    Producer::Producer(scheduler::Scheduler &scheduler, uint64_t max_num_tasks, size_t num_high_prod,
                       size_t num_med_prod, size_t num_low_prod)
            : scheduler_{scheduler},
              max_num_tasks_{max_num_tasks},
              tasks_created_{0},
              num_high_prod_{num_high_prod},
              num_med_prod_{num_med_prod},
              num_low_prod_{num_low_prod},
              high_producers_{},
              medium_producers_{},
              low_producers_{} {

        high_producers_.reserve(num_high_prod_);
        medium_producers_.reserve(num_med_prod_);
        low_producers_.reserve(num_low_prod_);
    }

    void Producer::high_worker() {
        while (true) {
            uint64_t id = tasks_created_.fetch_add(1);
            if (id >= max_num_tasks_) break;
            scheduler_.submit_task(task::Task{id, task::PRIORITY::HIGH, std::chrono::microseconds(100)});
            // std::this_thread::sleep_for(std::chrono::microseconds(100));
        }
    }

    void Producer::medium_worker() {
        while (true) {
            uint64_t id = tasks_created_.fetch_add(1);
            if (id >= max_num_tasks_) break;
            scheduler_.submit_task(
                    task::Task{id, task::PRIORITY::MEDIUM, std::chrono::microseconds(500)});
            // std::this_thread::sleep_for(std::chrono::microseconds(500));
        }
    }

    void Producer::low_worker() {
        while (tasks_created_ < max_num_tasks_) {
            uint64_t id = tasks_created_.fetch_add(1);
            if (id >= max_num_tasks_) break;
            scheduler_.submit_task(task::Task{id, task::PRIORITY::LOW, std::chrono::microseconds(1000)});
            // std::this_thread::sleep_for(std::chrono::microseconds(1000));
        }
    }

    void Producer::create_high_producers() {
        for (size_t producer = 0; producer < num_high_prod_; producer++) {
            high_producers_.emplace_back(&Producer::high_worker, this);
        }
    }

    void Producer::create_medium_producers() {
        for (size_t producer = 0; producer < num_med_prod_; producer++) {
            medium_producers_.emplace_back(&Producer::medium_worker, this);
        }
    }

    void Producer::create_low_producers() {
        for (size_t producer = 0; producer < num_low_prod_; producer++) {
            low_producers_.emplace_back(&Producer::low_worker, this);
        }
    }

    void Producer::start() {
        this->create_high_producers();
        this->create_medium_producers();
        this->create_low_producers();
    }

    void Producer::stop() {

        for (auto &t: high_producers_) {
            t.join();
        }

        for (auto &t: medium_producers_) {
            t.join();
        }

        for (auto &t: low_producers_) {
            t.join();
        }
    }
} // namespace producer


