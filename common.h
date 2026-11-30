#pragma once
#include <string>

struct Asset {
    int id;
    std::string name;
    std::string location;
    std::string status;
};

const int MIN_URGENCY = 1;
const int MAX_URGENCY = 5;

const std::string DEFAULT_STATUS    = "Operational";
const std::string STATUS_DISPATCHED = "Dispatched";
