cmake_minimum_required(VERSION 3.15)
project(TradingAnalyticsMMAP VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native -pthread")

add_executable(trading_analytics
    src/main.cpp
    src/parser.cpp
    src/analytics.cpp
    src/pipeline.cpp
)

target_include_directories(trading_analytics PRIVATE include)

find_package(Threads REQUIRED)
target_link_libraries(trading_analytics PRIVATE Threads::Threads)
