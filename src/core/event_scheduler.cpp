/*
 * LLM Serving Scheduler Engine
 * 
 * Copyright (c) 2026 João Felipe De Souza
 * Licensed under the MIT License.
 */


#include "event_scheduler.h"
#include <algorithm>

EventScheduler::EventScheduler(int num_gpus, double sim_end)
    : NUM_GPUS(num_gpus),
      SIM_END(sim_end),
      gpu_next_free_time(num_gpus, 0.0) {}

void EventScheduler::schedule_arrival(const Request& req) {

    if (req.arrival_time > SIM_END)
        return;

    Event e;
    e.time = req.arrival_time;
    e.type = EventType::ARRIVAL;
    e.gpu_id = -1;
    e.request = req;

    event_queue.push(e);
}

void EventScheduler::run() {

    while (!event_queue.empty()) {

        Event event = event_queue.top();

        if (event.time > SIM_END)
            break;

        event_queue.pop();
        now = event.time;

        if (event.type == EventType::ARRIVAL)
            handle_arrival(event);
        else
            handle_departure(event);
    }
}

void EventScheduler::handle_arrival(const Event& event) {

    total_arrivals++;

    size_t queue_size = request_queue.size();

    double full_batch_time = ALPHA + BETA * BATCH_MAX;
    size_t batches_ahead = queue_size / BATCH_MAX;

    double estimated_finish =
        now + (batches_ahead + 1) * full_batch_time;

    if (estimated_finish > event.request.deadline) {
        metrics.reject();
        return;
    }

    request_queue.push(event.request);

    try_schedule();
}

void EventScheduler::handle_departure(const Event& event) {

    double latency = event.time - event.request.arrival_time;
    metrics.record(latency);

    try_schedule();
}

void EventScheduler::try_schedule() {

    for (int gpu = 0; gpu < NUM_GPUS; ++gpu) {

        if (request_queue.empty())
            return;

        // GPU só pode iniciar se já estiver livre
        if (gpu_next_free_time[gpu] > now)
            continue;

        launch_batch(gpu);
    }
}

void EventScheduler::launch_batch(int gpu_id) {

    size_t batch_size =
        std::min(BATCH_MAX, request_queue.size());

    std::vector<Request> batch;

    for (size_t i = 0; i < batch_size; ++i) {
        batch.push_back(request_queue.top());
        request_queue.pop();
    }

    double service_time =
        ALPHA + BETA * batch_size;

    double start_time =
        std::max(now, gpu_next_free_time[gpu_id]);

    double finish_time = start_time + service_time;

    gpu_next_free_time[gpu_id] = finish_time;

    for (auto& r : batch) {

        if (finish_time > SIM_END)
            continue;

        Event departure;
        departure.time = finish_time;
        departure.type = EventType::DEPARTURE;
        departure.gpu_id = gpu_id;
        departure.request = r;

        event_queue.push(departure);
    }
}

Metrics EventScheduler::get_metrics() const {
    return metrics;
}

size_t EventScheduler::get_total_arrivals() const {
    return total_arrivals;
}

size_t EventScheduler::get_backlog() const {
    return request_queue.size();
}