/*
 * LLM Serving Scheduler Engine
 * 
 * Copyright (c) 2026 João Felipe De Souza
 * Licensed under the MIT License.
 */



#pragma once
#include <queue>
#include <vector>
#include "request.h"
#include "metrics.h"

enum class EventType {
    ARRIVAL,
    DEPARTURE
};

struct Event {
    double time;
    EventType type;
    int gpu_id;
    Request request;

    bool operator>(const Event& other) const {
        return time > other.time;
    }
};

struct DeadlineCompare {
    bool operator()(const Request& a, const Request& b) const {
        return a.deadline > b.deadline;
    }
};

class EventScheduler {
public:
    EventScheduler(int num_gpus, double sim_end);

    void schedule_arrival(const Request& req);
    void run();

    Metrics get_metrics() const;
    size_t get_total_arrivals() const;
    size_t get_backlog() const;

private:
    double now = 0.0;
    double SIM_END;

    int NUM_GPUS;

    const size_t BATCH_MAX = 32;
    const double ALPHA = 0.001;
    const double BETA  = 0.0005;

    std::vector<double> gpu_next_free_time;

    std::priority_queue<Request,
                        std::vector<Request>,
                        DeadlineCompare> request_queue;

    std::priority_queue<Event,
                        std::vector<Event>,
                        std::greater<Event>> event_queue;

    Metrics metrics;
    size_t total_arrivals = 0;

    void handle_arrival(const Event& event);
    void handle_departure(const Event& event);
    void try_schedule();
    void launch_batch(int gpu_id);
};