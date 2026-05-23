#pragma once

#include "structs.hpp"
#include <unordered_map>
#include <string>

Metrics compute_metrics(const StockBlock& block);

class analytics
{
private:
    const std::string filename;
    std::unordered_map<uint16_t, Metrics> analytics_results;
public:
    analytics(const std::string filename, size_t count);
    
    void save_all_metrics_to_file();
    bool load_all_metrics_from_file();

    inline const std::unordered_map<uint16_t, Metrics>& 
    get_results() const {
        return analytics_results;
    }

    void add_result(const Metrics& met) {
        analytics_results[met.ticker_id] = met;
    }
};
