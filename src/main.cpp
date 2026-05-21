#include "loader.hpp"
#include "analytics.hpp"
#include "pipeline.hpp"
#include <iostream>
#include <iomanip>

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

    loader l(binary_path, metadata_path);

    std::cout << "number of loaded rows: " << l.count() << std::endl;

    // const StockDay* temp = l.data();
    // for (int i = 0; i < 20; i++) 
    // {
    //     std::cout << temp[i].ticker_id << " " << temp[i].volume << std::endl;
    // }

    const StockBlock temp = l.get_stock_blocks().at(0);
    std::string ticker = l.get_tickers().at(temp.data->ticker_id);

    // std::cout << "Ticker name: " << ticker << "\n"
    //           << "Number of rows: " << temp.count << "\n"
    //           << "First date: " << temp.data[0].date << "\n"
    //           << "Last date: " << temp.data[temp.count - 1].date << "\n"
    //           << "First close: " << temp.data[0].close << "\n"
    //           << "Last close: " << temp.data[temp.count].close << std::endl;

    analytics a;
    Metrics m = a.compute_metrics(temp);

    std::cout << std::fixed << std::setprecision(4)
              << "Ticker name: " << ticker
              << "\nATH: $" << m.all_time_high << " on " << m.ath_date
              << "\nATL: $" << m.all_time_low << " on " << m.atl_date
              << "\nMDV: " << m.max_daily_volatility << "% on " << m.mdv_date
              << "\nLongest bull run: " << m.longest_bull_run << " days"
              << "\nTotal shares vol: " << m.total_shares_volume
              << "\nTotal dollar vol: " << m.total_dollar_volume
              << "\nVWAP: " << m.vwap
              << "\nSMA: " << m.simple_moving_avg
              << "\nAvg daily vol: " << m.avg_daily_volume << std::endl;

    a.save_metrics_to_file(m, "results.txt", ticker);
}