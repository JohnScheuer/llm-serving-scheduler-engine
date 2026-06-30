/*
 * LLM Serving Scheduler Engine
 * 
 * Copyright (c) 2026 João Felipe De Souza
 * Licensed under the MIT License.
 */


#include <iostream>
#include "core/event_scheduler.h"
#include "simulation/poisson_generator.h"

int main() {

    int num_gpus = 4;      // altere para 1,2,4
    double sla = 0.02;
    double T_SIM = 10.0;

    for (int lambda = 1000; lambda <= 12000; lambda += 1000) {

        EventScheduler scheduler(num_gpus, T_SIM);

        PoissonGenerator generator(lambda, sla, T_SIM);
        auto requests = generator.generate();

        for (auto& r : requests)
            scheduler.schedule_arrival(r);

        scheduler.run();

        Metrics m = scheduler.get_metrics();

        size_t arrivals = scheduler.get_total_arrivals();
        size_t backlog  = scheduler.get_backlog();

        double throughput = m.get_completed() / T_SIM;

        std::cout << "Lambda target: " << lambda
                  << " | Arrivals: " << arrivals
                  << " | Completed: " << m.get_completed()
                  << " | Rejected: " << m.get_rejected()
                  << " | Backlog: " << backlog
                  << " | Throughput: " << throughput
                  << " | P99: " << m.p99()
                  << "\n";
    }

    return 0;
}