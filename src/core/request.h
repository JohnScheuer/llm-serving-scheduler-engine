/*
 * LLM Serving Scheduler Engine
 * 
 * Copyright (c) 2026 João Felipe De Souza
 * Licensed under the MIT License.
 */


#pragma once

struct Request {
    int id;
    double arrival_time;
    double deadline;
    double service_time;
};