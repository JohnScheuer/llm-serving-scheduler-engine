/*
 * LLM Serving Scheduler Engine
 * 
 * Copyright (c) 2026 João Felipe De Souza
 * Licensed under the MIT License.
 */


#include "poisson_generator.h"
#include <random>
#include <cmath>

PoissonGenerator::PoissonGenerator(double lambda_,
                                   double sla_,
                                   double simulation_time_)
    : lambda(lambda_),
      sla(sla_),
      sim_time(simulation_time_) {}

std::vector<Request> PoissonGenerator::generate() {

    std::vector<Request> requests;

    std::mt19937 gen(42);
    std::uniform_real_distribution<> dist(0.0, 1.0);

    double current_time = 0.0;
    int id = 0;

    while (current_time < sim_time) {

        double U = dist(gen);
        double inter_arrival = -std::log(U) / lambda;
        current_time += inter_arrival;

        if (current_time > sim_time)
            break;

        Request r;
        r.id = id++;
        r.arrival_time = current_time;
        r.deadline = current_time + sla;

        requests.push_back(r);
    }

    return requests;
}