/*
 * LLM Serving Scheduler Engine
 * 
 * Copyright (c) 2026 João Felipe De Souza
 * Licensed under the MIT License.
 */


#pragma once
#include <vector>
#include <algorithm>
#include <numeric>

class Metrics {
public:
    void record(double latency) {
        latencies.push_back(latency);
        completed++;
    }

    void reject() {
        rejected++;
    }

    double percentile(double p) {
        if (latencies.empty()) return 0.0;

        std::vector<double> tmp = latencies;
        std::sort(tmp.begin(), tmp.end());

        size_t idx = static_cast<size_t>(p * tmp.size());
        if (idx >= tmp.size())
            idx = tmp.size() - 1;

        return tmp[idx];
    }

    double p99() { return percentile(0.99); }

    int get_completed() const { return completed; }
    int get_rejected() const { return rejected; }

private:
    std::vector<double> latencies;
    int completed = 0;
    int rejected = 0;
};