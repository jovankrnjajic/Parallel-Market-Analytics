#pragma once

struct Metrics
{
    /* data */
};

class analytics
{
private:
    /* data */
public:
    analytics(/* args */);
    ~analytics();

    Metrics compute_metrics(const StockBlock& block);
};