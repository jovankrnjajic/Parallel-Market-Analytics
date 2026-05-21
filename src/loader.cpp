#include "loader.hpp"

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>

loader::loader(
    const std::string& binary_path,
    const std::string& metadata_path
)
{
    // metadata csv
    std::ifstream metadata_file(metadata_path);

    if (!metadata_file.is_open())
    {
        throw std::runtime_error("Failed to open metadata file");
    }
    
    std::string line;

    // skip header
    std::getline(metadata_file, line);

    while (std::getline(metadata_file, line))
    {
        std::stringstream ss(line);

        std::string id_str;
        std::string ticker;

        std::getline(ss, id_str, ',');
        std::getline(ss, ticker);

        uint16_t id = static_cast<uint16_t>(std::stoi(id_str));

        id_to_ticker[id] = ticker;
    }

    metadata_file.close();

    // open binary file
    fd = open(binary_path.c_str(), O_RDONLY);

    if (fd == -1)
    {
        throw std::runtime_error("Failed to open binary file");
    }

    struct stat sb{};

    if (fstat(fd, &sb) == -1)
    {
        close(fd);

        throw std::runtime_error("Failed to get file size");
    }

    file_size = sb.st_size;

    mapped_data = mmap(
        nullptr,
        file_size,
        PROT_READ,
        MAP_PRIVATE,
        fd,
        0
    );

    if (mapped_data == MAP_FAILED)
    {
        close(fd);

        throw std::runtime_error("Failed to mmap file");
    }
}

loader::~loader()
{
    if (mapped_data && mapped_data != MAP_FAILED)
    {
        munmap(mapped_data, file_size);
    }

    if (fd != -1)
    {
        close(fd);
    }
}

const StockDay* loader::data() const
{
    return static_cast<const StockDay*>(mapped_data);
}

size_t loader::count() const
{
    return file_size / sizeof(StockDay);
}