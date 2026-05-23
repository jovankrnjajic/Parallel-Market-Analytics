#pragma once

#include "structs.hpp"
#include <string>
#include <unordered_map>

class loader
{
private:
    int fd;
    size_t file_size;
    void* mapped_data;
    std::unordered_map<uint16_t, std::string> id_to_ticker;
    std::vector<StockBlock> stock_blocks;

    inline const StockDay* data() const
    {
        return static_cast<const StockDay*>(mapped_data);
    }
public:
    loader(
        const std::string& metadata_path
    );
    ~loader();

    void load_data(const std::string& binary_path);

    inline size_t count() const
    {
        return file_size / sizeof(StockDay);
    }

    inline const std::vector<StockBlock>&
    get_stock_blocks() const
    {
        return stock_blocks;
    }

    inline const std::unordered_map<uint16_t, std::string>&
    get_tickers() const
    {
        return id_to_ticker;
    }
};
