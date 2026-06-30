/*
 * LLM Serving Scheduler Engine
 * 
 * Copyright (c) 2026 João Felipe De Souza
 * Licensed under the MIT License.
 */


#pragma once
#include <vector>
#include "../core/request.h"

class PoissonGenerator {
public:
    PoissonGenerator(double lambda,
                     double sla,
                     double simulation_time);

    std::vector<Request> generate();

private:
    double lambda;
    double sla;
    double sim_time;
};