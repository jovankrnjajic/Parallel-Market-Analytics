#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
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

class loader
{
private:
    int fd;
    size_t file_size;
    void* mapped_data;
    std::unordered_map<uint16_t, std::string> id_to_ticker;
    std::unordered_map<uint16_t, StockBlock> stock_blocks;
public:
    loader(
        const std::string& metadata_path
    );
    ~loader();

    void load_data(const std::string& binary_path);

    inline const StockDay* data() const
    {
        return static_cast<const StockDay*>(mapped_data);
    }

    inline size_t count() const
    {
        return file_size / sizeof(StockDay);
    }

    inline const std::unordered_map<uint16_t, StockBlock>&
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
