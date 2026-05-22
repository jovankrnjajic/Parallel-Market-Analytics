#include "loader.hpp"
#include "analytics.hpp"
#include "pipeline.hpp"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cctype>

#define MENU_WIDTH 75

void printCentral(std::string text) 
{
    if (text.length() >= MENU_WIDTH) {
        std::cout << text << "\n";
        return;
    }
    int space = (MENU_WIDTH - text.length()) / 2;
    std::cout << std::string(MENU_WIDTH, '=') << "\n";
    std::cout << std::string(space, ' ') << text << "\n";
    std::cout << std::string(MENU_WIDTH, '=') << "\n";
}

void genericTopList(std::vector<Metrics> &v, 
                  std::unordered_map<uint16_t, std::string>& tickers,
                  std::string title,
                  int list_size,
                  auto getField)
{
    std::sort(v.begin(), v.end(), [&](const auto& a, const auto& b) {
        return getField(a) > getField(b);
    });

    printCentral("TOP " + std::to_string(list_size) + ": " + title);
    std::cout << std::left << std::setw(8) << "Rang" << std::setw(12) << "Ticker" << "Value\n";
    std::cout << std::string(MENU_WIDTH, '-') << "\n";

    std::cout << std::fixed << std::setprecision(4);

    int limit = std::min(list_size, (int)v.size());
    for (int i = 0; i < limit; ++i) {
        std::cout << std::left 
                << " #" << std::setw(6) << (i + 1) 
                << std::setw(12) << tickers[v[i].ticker_id]
                << (double)getField(v[i]) << "\n";
    }

    std::cout << std::string(MENU_WIDTH, '=') << "\n\n";
    std::cout << std::defaultfloat;
}

std::string date_to_str(uint32_t date_int)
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

void showCompanyMetrics(const std::vector<Metrics>& v,
                        std::unordered_map<uint16_t, size_t>& metrics_index,
                        uint16_t ticker_id, std::string ticker)
{
    auto index_it = metrics_index.find(ticker_id);
    if (index_it != metrics_index.end())
    {
        const auto& m = v[index_it->second];

        printCentral("METRICS OF COMPANY: " + ticker);
        std::cout << std::fixed << std::setprecision(4);

        std::cout << std::left
          << "  " << std::setw(39) << "All-Time High (ATH):" << m.all_time_high << " on " << date_to_str(m.ath_date) << "\n"
          << "  " << std::setw(39) << "All-Time Low (ATL):" << m.all_time_low << " on " << date_to_str(m.atl_date) << "\n"
          << "  " << std::setw(39) << "Max Daily Volatility:" << m.max_daily_volatility << " % on " << date_to_str(m.mdv_date) << "\n"
          << "  " << std::setw(39) << "Total Shares Volume:" << m.total_shares_volume << "\n"
          << "  " << std::setw(39) << "Total Dollar Volume:" << m.total_dollar_volume << "\n"
          << "  " << std::setw(39) << "Average Daily Volume:" << m.avg_daily_volume << "\n"
          << "  " << std::setw(39) << "Volume Weighted Average Price (VWAP):" << m.vwap << "\n"
          << "  " << std::setw(39) << "Simple Moving Average (SMA):" << m.simple_moving_avg << "\n"
          << "  " << std::setw(39) << "Longest Bull Run:" << m.longest_bull_run << " days\n";

        std::cout << std::string(MENU_WIDTH, '=') << "\n";
        std::cout << std::defaultfloat;
    }
    
}

void console_menu(std::vector<Metrics> &metrics_vec, 
                  std::unordered_map<uint16_t, std::string>& tickers,
                  std::unordered_map<uint16_t, size_t>& metrics_index)
{    
    printCentral("TRADING ANALYTICS");

    std::cout << std::left; 
    std::cout << "  " << std::setw(4) << "[1]" << "All metrics of one company\n";
    std::cout << "  " << std::setw(4) << "[2]" << "Top list for Total Dollar Volume\n";
    std::cout << "  " << std::setw(4) << "[3]" << "Top list for Max Daily Volatility\n";
    std::cout << "  " << std::setw(4) << "[4]" << "Top list for Longest Bull Run\n";
    std::cout << std::string(MENU_WIDTH, '-') << "\n";
    std::cout << "  " << std::setw(4) << "[0]" << "Exit\n";
    std::cout << std::string(MENU_WIDTH, '=') << "\n\n";

    int num, top_list_size;
    do
    {
        std::cout << " Enter [0-4]: ";
        std::cin >> num;

        switch (num)
        {
        case 1:{
            std::string ticker;
            std::cout << "Enter company ticker (e.g. AAPL, TSLA): ";
            std::cin >> ticker;

            std::transform(ticker.begin(), ticker.end(), ticker.begin(), [](unsigned char c) {
                return std::toupper(c);
            });

            auto it = std::find_if(tickers.begin(), tickers.end(),
                        [&ticker](const auto& pair) {
                            return pair.second == ticker;
                        });

            if (it != tickers.end())
            {
                showCompanyMetrics(metrics_vec, metrics_index, it->first, ticker);
            }
            
            break;
        }
        case 2:{
            std::cout << "Enter the size of the list: ";
            std::cin >> top_list_size;
            if (top_list_size > 0)
            {
                genericTopList(metrics_vec, tickers, "Total Dollar Volume", top_list_size,
                                [](const auto& k){ return k.total_dollar_volume; });
            }
            
            break;
        }
        case 3:{
            std::cout << "Enter the size of the list: ";
            std::cin >> top_list_size;
            if (top_list_size > 0)
            {
                genericTopList(metrics_vec, tickers, "Max Daily Volatility", top_list_size,
                                [](const auto& k){ return k.max_daily_volatility; });
            }
            
            break;
        }
        case 4:{
            std::cout << "Enter the size of the list: ";
            std::cin >> top_list_size;
            if (top_list_size > 0)
            {
                genericTopList(metrics_vec, tickers, "Longest Bull Run", top_list_size,
                                [](const auto& k){ return k.longest_bull_run; });
            }
            
            break;
        }
        
        default:
            break;
        }
    } while (num != 0);
    
}

int main(int argc, char* argv[])
{
    if (argc != 3)
    {
        std::cerr << "Usage:\n";
        std::cerr << "./trading_analytics <binary_file> <metadata_file>\n";

        return 1;
    }

    std::string binary_path = argv[1];
    std::string metadata_path = argv[2];

    try
    {
        loader l(metadata_path);
        auto tickers = l.get_tickers();

        analytics a;
        std::vector<Metrics> metric_vec;
        metric_vec.reserve(tickers.size());

        std::unordered_map<uint16_t, size_t> metrics_index;
        metrics_index.reserve(metric_vec.size());
        
        if (!a.load_all_metrics_from_file("results.txt", metric_vec))
        {
            try
            {
                l.load_data(binary_path);
            }
            catch(const std::exception& e)
            {
                std::cerr << e.what() << '\n';
                return 1;
            }
            
            auto blocks = l.get_stock_blocks();

            for (const auto &block : blocks)
            {
                metric_vec.emplace_back(a.compute_metrics(block.second));
            }
            
            a.save_all_metrics_to_file(metric_vec, "../results.txt");

            for (size_t i = 0; i < metric_vec.size(); i++)
            {
                metrics_index[metric_vec[i].ticker_id] = i;
            }
            
        }
        
        console_menu(metric_vec, tickers, metrics_index);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}