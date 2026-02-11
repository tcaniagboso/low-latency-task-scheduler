#include "../include/scheduler.hpp"

namespace scheduler {

    Scheduler::Scheduler(uint64_t max_num_tasks)
            : max_num_tasks_{max_num_tasks},
              high_queue_{},
              medium_queue_{},
              low_queue_{},
              queue_mutex_{},
              cv_{},
              num_workers_{std::thread::hardware_concurrency()},
              workers_{},
              latencies_(num_workers_, std::vector<std::vector<uint64_t>>(3)),
              tasks_executed_{0},
              shutting_down_{false} {
        workers_.reserve(num_workers_);
    }

    Scheduler::Scheduler(uint64_t max_num_tasks, size_t num_workers)
            : max_num_tasks_{max_num_tasks},
              high_queue_{},
              medium_queue_{},
              low_queue_{},
              queue_mutex_{},
              cv_{},
              num_workers_{num_workers},
              workers_{},
              latencies_(num_workers_, std::vector<std::vector<uint64_t>>(3)),
              tasks_executed_{0},
              shutting_down_{false} {
        workers_.reserve(num_workers_);
    }

    void Scheduler::submit_task(task::Task task) {
        {
            std::lock_guard<std::mutex> lock{queue_mutex_};
            task.queued_at_ = std::chrono::steady_clock::now();
            task::PRIORITY priority = task.priority_;
            if (priority == task::PRIORITY::HIGH) {
                high_queue_.push(task);
            } else if (priority == task::PRIORITY::MEDIUM) {
                medium_queue_.push(task);
            } else {
                low_queue_.push(task);
            }
        }
        cv_.notify_one();
    }


    void Scheduler::execute_task(size_t worker_id, task::Task &task) {
        task.started_at_ = std::chrono::steady_clock::now();
        // std::this_thread::sleep_for(task.duration_);
        task.completed_at_ = std::chrono::steady_clock::now();
        uint64_t latency = std::chrono::duration_cast<std::chrono::microseconds>(
                task.started_at_ - task.queued_at_).count();
        latencies_[worker_id][static_cast<size_t>(task.priority_)].push_back(latency);
    }

    void Scheduler::worker(size_t worker_id) {
        while (true) {
            std::unique_lock lock{queue_mutex_};
            cv_.wait(lock, [&]() {
                return !high_queue_.empty()
                       || !low_queue_.empty()
                       || !medium_queue_.empty()
                       || shutting_down_;
            });

            if (shutting_down_ &&
                high_queue_.empty() &&
                medium_queue_.empty() &&
                low_queue_.empty()) {
                break;
            }

            task::Task task{};

            if (!high_queue_.empty()) {
                task = high_queue_.front();
                high_queue_.pop();
            } else if (!medium_queue_.empty()) {
                task = medium_queue_.front();
                medium_queue_.pop();
            } else if (!low_queue_.empty()) {
                task = low_queue_.front();
                low_queue_.pop();
            } else {
                continue;
            }

            lock.unlock();
            execute_task(worker_id, task);
            tasks_executed_++;

            if (tasks_executed_ >= max_num_tasks_) {

                {
                    std::lock_guard<std::mutex> shut_lock(queue_mutex_);
                    shutting_down_ = true;
                }

                cv_.notify_all();
            }
        }
    }

    void Scheduler::create_workers() {

        for (size_t worker_id = 0; worker_id < num_workers_; worker_id++) {
            workers_.emplace_back(&Scheduler::worker, this, worker_id);
        }
    }

    void Scheduler::start() {
        this->create_workers();
    }

    void Scheduler::stop() {
        for (auto &t: workers_) {
            t.join();
        }
    }

    std::vector<std::vector<std::vector<uint64_t>>> Scheduler::get_latencies() const {
        return latencies_;
    }
} // namespace scheduler