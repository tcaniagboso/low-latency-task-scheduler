#include <algorithm>
#include <chrono>
#include <iostream>

#include "../include/producer.hpp"

void transform_array(std::vector<std::vector<uint64_t>> &transformed_latencies,
                     const std::vector<std::vector<std::vector<uint64_t>>> &latencies) {

    for (const auto &latency_v: latencies) {
        size_t n = latency_v.size();
        for (size_t i = 0; i < n; i++) {
            transformed_latencies[i].insert(transformed_latencies[i].end(), latency_v[i].begin(), latency_v[i].end());
        }
    }
}

std::tuple<uint64_t, uint64_t, double> compute(const std::vector<uint64_t> &latency) {
    if (latency.empty()) return {};
    uint64_t sum = latency[0];
    uint64_t max_latency = latency[0];
    uint64_t min_latency = latency[0];

    size_t n = latency.size();

    for (size_t i = 1; i < n; i++) {
        uint64_t cur = latency[i];
        sum += cur;
        max_latency = std::max(max_latency, cur);
        min_latency = std::min(min_latency, cur);
    }

    double avg_latency = static_cast<double>(sum) / static_cast<double>(n);

    return {max_latency, min_latency, avg_latency};
}

void print_data(std::tuple<double, uint64_t, uint64_t, uint64_t> data, const std::string &priority) {
    auto [avg, max_l, min_l, p_95] = data;
    std::cout << priority << " Priority:" << std::endl;
    std::cout << "\t" << "Average latency (microseconds): " << avg << std::endl;
    std::cout << "\t" << "Max latency (microseconds): " << max_l << std::endl;
    std::cout << "\t" << "Min latency (microseconds): " << min_l << std::endl;
    std::cout << "\t" << "95th percentile (microseconds): " << p_95 << std::endl;
    std::cout << std::endl;
}


int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cout << "Usages:" << std::endl;
        std::cout << "./program" << "[# max_num_tasks]" << std::endl;

        return -1;
    }

    uint64_t max_tasks = std::stoull(argv[1]);

    scheduler::Scheduler scheduler{max_tasks};
    producer::Producer producer{scheduler, max_tasks};

    std::chrono::time_point<std::chrono::steady_clock> start = std::chrono::steady_clock::now();

    producer.start();
    scheduler.start();
    producer.stop();
    scheduler.stop();

    std::chrono::time_point<std::chrono::steady_clock> end = std::chrono::steady_clock::now();

    double seconds = std::chrono::duration<double>(end - start).count();
    double throughput = static_cast<double>(max_tasks) / seconds;

    std::vector<std::vector<uint64_t>> merged_latencies(3);
    const auto &latencies = scheduler.get_latencies();

    transform_array(merged_latencies, latencies);

    auto &high_latencies = merged_latencies[0];
    auto [high_max_elem, high_min_elem, high_avg] = compute(high_latencies);
    size_t high_95_idx = (high_latencies.size() - 1) * 0.95;
    std::nth_element(high_latencies.begin(), high_latencies.begin() + high_95_idx, high_latencies.end());
    uint64_t high_95 = high_latencies[high_95_idx];

    auto &med_latencies = merged_latencies[1];
    auto [med_max_elem, med_min_elem, med_avg] = compute(med_latencies);
    size_t med_95_idx = (med_latencies.size() - 1) * 0.95;
    std::nth_element(med_latencies.begin(), med_latencies.begin() + med_95_idx, med_latencies.end());
    uint64_t med_95 = med_latencies[med_95_idx];

    auto &low_latencies = merged_latencies[2];
    auto [low_max_elem, low_min_elem, low_avg] = compute(low_latencies);
    size_t low_95_idx = (low_latencies.size() - 1) * 0.95;
    std::nth_element(low_latencies.begin(), low_latencies.begin() + low_95_idx, low_latencies.end());
    uint64_t low_95 = low_latencies[low_95_idx];

    print_data({high_avg, high_max_elem, high_min_elem, high_95}, "HIGH");
    print_data({med_avg, med_max_elem, med_min_elem, med_95}, "MEDIUM");
    print_data({low_avg, low_max_elem, low_min_elem, low_95}, "LOW");

    std::cout << "Throughput: " << throughput << " tasks / second" << std::endl;

    return 0;
}

