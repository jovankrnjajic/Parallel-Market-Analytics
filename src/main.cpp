#include "loader.hpp"
//#include "analytics.hpp"
//#include "pipeline.hpp"
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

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

    const StockDay* temp = l.data();
    for (int i = 0; i < 20; i++) 
    {
        std::cout << temp[i].ticker_id << " " << temp[i].volume << std::endl;
    }
}