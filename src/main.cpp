#include "loader.hpp"
#include "analytics.hpp"
#include "pipeline.hpp"
#include "ui.hpp"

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

        analytics a("../results.txt", tickers.size());
        
        if (!a.load_all_metrics_from_file())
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

            compute_all_metrics_parallel(a, blocks, l.count());

            a.save_all_metrics_to_file();
        }

        auto analytics_results = a.get_results();
        
        console_menu(analytics_results, tickers);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}