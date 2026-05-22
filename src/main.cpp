#include "loader.hpp"
#include "analytics.hpp"
#include "pipeline.hpp"
#include <iostream>
#include <iomanip>

void printCentral(std::string text, int width) {
    if (text.length() >= width) {
        std::cout << text << "\n";
        return;
    }
    int space = (width - text.length()) / 2;
    std::cout << std::string(space, ' ') << text << "\n";
}

void console_menu(std::vector<Metrics> &metrics_vec)
{
    const int MENU_WIDTH = 44;
    
    std::cout << std::string(MENU_WIDTH, '=') << "\n";
    printCentral("TRADING ANALYTICS", MENU_WIDTH);
    std::cout << std::string(MENU_WIDTH, '=') << "\n\n";

    std::cout << std::left; 
    std::cout << "  " << std::setw(4) << "[1]" << "Option 1\n";
    std::cout << "  " << std::setw(4) << "[2]" << "Option 2\n";
    std::cout << "  " << std::setw(4) << "[3]" << "Option 3\n";
    std::cout << std::string(MENU_WIDTH, '-') << "\n";
    std::cout << "  " << std::setw(4) << "[0]" << "Exit\n";
    std::cout << std::string(MENU_WIDTH, '=') << "\n\n";

    int num;
    do
    {
        std::cout << " Enter [0-3]: ";
        std::cin >> num;

        switch (num)
        {
        case 1:
            /* code */
            break;
        case 2:
            /* code */
            break;
        case 3:
            /* code */
            break;
        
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
        }
        
        console_menu(metric_vec);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}