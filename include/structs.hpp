#pragma once

#include <cstdint>
#include <limits>
#include <cstddef>
#include <vector>

#pragma pack(push, 1)

struct StockDay
{
    uint16_t ticker_id;

    uint32_t date;

    float open;
    float high;
    float low;
    float close;

    uint64_t volume;
};

#pragma pack(pop)

struct StockBlock
{
    const StockDay* data;
    size_t count;
};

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

struct WorkerLoad
{
    size_t total_rows = 0;

    std::vector<const StockBlock*> assigned_blocks;
};