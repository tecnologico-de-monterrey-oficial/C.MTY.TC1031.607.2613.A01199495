#pragma once
#include "GraphBase.h"

template <typename T = std::string>
class GraphM : public GraphBase<T, true> {
public:
    using GraphBase<T, true>::GraphBase;
};
