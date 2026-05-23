#pragma once

#include "analytics.hpp"

void compute_all_metrics_parallel(
    analytics& a,
    std::vector<StockBlock>& blocks,
    size_t count
);
