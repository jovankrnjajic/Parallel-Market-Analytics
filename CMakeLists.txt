cmake_minimum_required(VERSION 3.15)

project(TradingAnalyticsMMAP VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(trading_analytics
    src/main.cpp
    src/loader.cpp
    src/analytics.cpp
    src/pipeline.cpp
)

target_include_directories(trading_analytics PRIVATE include)

find_package(Threads REQUIRED)

target_link_libraries(
    trading_analytics
    PRIVATE Threads::Threads
)

target_compile_options(
    trading_analytics
    PRIVATE
    $<$<CONFIG:Release>:-O3 -march=native>
)