#pragma once

#include "loader.hpp"
#include <cstdint>
#include <limits>
#include <vector>

struct Metrics
{
    uint16_t ticker_id;

    uint32_t ath_date = 0;
    float all_time_high = 
        std::numeric_limits<float>::lowest();
    
    uint32_t atl_date = 0;
    float all_time_low = 
        std::numeric_limits<float>::max();

    uint32_t mdv_date = 0;
    float max_daily_volatility = 0.0f;
    uint16_t longest_bull_run = 0;

    uint64_t total_shares_volume = 0;
    double total_dollar_volume = 0.0;
    float vwap = 0.0f;

    float avg_daily_volume = 0.0f;
    float simple_moving_avg = 0.0f;
};

class analytics
{
private:
    std::string date_to_str(uint32_t date_int);
public:
    analytics(/* args */);
    ~analytics();

    Metrics compute_metrics(const StockBlock& block);
    void save_all_metrics_to_file(std::vector<Metrics>& metrics_vec, const std::string& filename);
    bool load_all_metrics_from_file(const std::string& filename, std::vector<Metrics>& metrics_vec);
};