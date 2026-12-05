#pragma once
#include <string>

template <typename T = std::string>
struct Edge {
    T source;
    T target;
    int weight = 0;
};
