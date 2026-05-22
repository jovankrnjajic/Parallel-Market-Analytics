#include "analytics.hpp"

#include <algorithm>
#include <fstream>
#include <iomanip>

analytics::analytics(/* args */)
{
}

analytics::~analytics()
{
}

Metrics analytics::compute_metrics(const StockBlock &block)
{
    Metrics met;

    const StockDay* days = block.data;
    size_t num_days = block.count;

    met.ticker_id = days[0].ticker_id;

    double sum_close = 0.0;
    float last_day_close = 0.0f;
    uint16_t bull_cnt = 0;

    for (size_t i = 0; i < num_days; i++)
    {
        const auto& day = days[i];

        if (day.high > met.all_time_high)
        {
            met.all_time_high = day.high;
            met.ath_date = day.date;
        }
        
        if (day.low < met.all_time_low)
        {
            met.all_time_low = day.low;
            met.atl_date = day.date;
        }
        
        float daily_volatility = (day.high - day.low)/ day.low * 100;

        if (daily_volatility > met.max_daily_volatility)
        {
            met.max_daily_volatility = daily_volatility;
            met.mdv_date = day.date;
        }
        
        met.total_shares_volume += day.volume;
        met.total_dollar_volume += static_cast<double>(day.volume) * day.close;
        sum_close += day.close;

        if (i > 0)
        {
            if (day.close > last_day_close)
            {
                bull_cnt++;
            }
            else
            {
                met.longest_bull_run = std::max(bull_cnt, met.longest_bull_run);
                bull_cnt = 0;
            }
        }
        last_day_close = day.close;
        
    }
    
    if (met.total_shares_volume > 0)
    {
        met.vwap = static_cast<float>(met.total_dollar_volume / met.total_shares_volume);
    }
    
    if (num_days > 0)
    {
        met.simple_moving_avg = sum_close / num_days;
        met.avg_daily_volume = met.total_shares_volume / num_days;
    }

    return met;
}

std::string analytics::date_to_str(uint32_t date_int)
{
    if (date_int == 0) return "N/A";

    uint32_t year = date_int / 10000;
    uint32_t month = (date_int % 10000) / 100;
    uint32_t day = date_int % 100;

    // format YYYY-MM-DD
    std::string date_str = std::to_string(year) + "-";
    
    if (month < 10) date_str += "0";
    date_str += std::to_string(month) + "-";
    
    if (day < 10) date_str += "0";
    date_str += std::to_string(day);

    return date_str;
}

void analytics::save_all_metrics_to_file(std::vector<Metrics>& metrics_vec, const std::string &filename)
{
    std::ofstream out(filename);
    if (!out.is_open()) 
    {
        return;
    }

    for (const Metrics& met : metrics_vec)
    {
        out << met.ticker_id << " ";
        out << met.all_time_high << " " << met.ath_date << " ";
        out << met.all_time_low << " " << met.atl_date << " ";
        out << met.max_daily_volatility << " " << met.mdv_date << " ";
        out << met.longest_bull_run << " ";
        out << met.total_shares_volume << " ";
        out << met.total_dollar_volume << " ";
        out << met.vwap << " ";
        out << met.simple_moving_avg << " ";
        out << met.avg_daily_volume << std::endl;
    }

    out.close();
}

bool analytics::load_all_metrics_from_file(const std::string &filename, std::vector<Metrics>& metrics_vec)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        return false;
    }

    std::string line;
    while (getline(file, line))
    {
        if (!line.empty())
        {
            std::istringstream ss(line);

            Metrics m;
            
            ss >> m.ticker_id >> m.all_time_high >> m.ath_date
               >> m.all_time_low >> m.atl_date >> m.max_daily_volatility
               >> m.mdv_date >> m.longest_bull_run >> m.total_shares_volume
               >> m.total_dollar_volume >> m.vwap
               >> m.simple_moving_avg >> m.avg_daily_volume;

            metrics_vec.emplace_back(m);
        }
        
    }
    
    return true;
}
