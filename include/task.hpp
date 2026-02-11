#pragma once

#include <chrono>

namespace task {
    enum class PRIORITY {
        HIGH,
        MEDIUM,
        LOW
    };

    struct Task {
        uint64_t id_{};
        PRIORITY priority_;
        std::chrono::microseconds duration_{};
        std::chrono::time_point<std::chrono::steady_clock> created_at_;
        std::chrono::time_point<std::chrono::steady_clock> queued_at_;
        std::chrono::time_point<std::chrono::steady_clock> started_at_;
        std::chrono::time_point<std::chrono::steady_clock> completed_at_;

        explicit Task() = default;
        explicit Task(uint64_t id, PRIORITY priority, std::chrono::microseconds duration)
                : id_{id},
                  priority_{priority},
                  duration_{duration},
                  created_at_{std::chrono::steady_clock::now()},
                  queued_at_{},
                  started_at_{},
                  completed_at_{} {}
    };
} // namespace task