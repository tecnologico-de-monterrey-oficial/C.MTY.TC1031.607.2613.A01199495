#pragma once
#include "GraphBase.h"

template <typename T = std::string>
class Graph : public GraphBase<T, false> {
public:
    using GraphBase<T, false>::GraphBase;
};
