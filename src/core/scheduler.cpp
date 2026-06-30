/*
 * LLM Serving Scheduler Engine
 * 
 * Copyright (c) 2026 João Felipe De Souza
 * Licensed under the MIT License.
 */


#include "scheduler.h"

Scheduler::Scheduler(double service_rate,
                     size_t max_batch_size,
                     size_t queue_threshold)
    : mu(service_rate),
      max_batch(max_batch_size),
      queue_limit(queue_threshold) {}

void Scheduler::submit(const Request& req) {

    if (request_queue.size() >= queue_limit) {
        metrics.reject();
        return;
    }

    request_queue.push(req);
}

void Scheduler::run() {

    // Processa enquanto houver pelo menos um batch completo
    while (!request_queue.empty()) {
        process_batch();
    }
}

void Scheduler::process_batch() {

    if (request_queue.empty())
        return;

    std::vector<Request> batch;

    while (!request_queue.empty() &&
           batch.size() < max_batch) {
        batch.push_back(request_queue.front());
        request_queue.pop();
    }

    // O servidor só começa quando a primeira requisição do batch chegou
    double earliest_arrival = batch.front().arrival_time;

    if (now < earliest_arrival)
        now = earliest_arrival;

    double batch_time = batch.size() / mu;
    double finish_time = now + batch_time;

    for (auto& r : batch) {

        double latency = finish_time - r.arrival_time;

        if (finish_time > r.deadline) {
            metrics.reject();
        } else {
            metrics.record(latency);
        }
    }

    now = finish_time;
}

Metrics Scheduler::get_metrics() const {
    return metrics;
}