#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>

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

class loader
{
private:
    int fd;
    size_t file_size;
    void* mapped_data;
    std::unordered_map<uint16_t, std::string> id_to_ticker;
public:
    loader(
        const std::string& binary_path,
        const std::string& metadata_path
    );
    ~loader();

    const StockDay* data() const;
    size_t count() const;
};
