#include "pipeline.hpp"
#include <future>
#include <algorithm>

static std::vector<WorkerLoad> distribute_work(
    std::vector<StockBlock>& blocks,
    size_t N
)
{
    std::sort(
        blocks.begin(),
        blocks.end(),

        [](const auto& a, const auto& b)
        {
            return a.count > b.count;
        }
    );

    std::vector<WorkerLoad> workers(N);

    for (const auto& block : blocks)
    {
        auto min_worker = std::min_element(
            workers.begin(),
            workers.end(),

            [](const auto& a, const auto& b)
            {
                return a.total_rows < b.total_rows;
            }
        );

        min_worker->assigned_blocks.push_back(&block);

        min_worker->total_rows += block.count;
    }

    return workers;
}

static std::vector<Metrics> process_worker(const WorkerLoad& worker)
{
    std::vector<Metrics> local_results;

    local_results.reserve(
        worker.assigned_blocks.size()
    );

    for (const auto* block : worker.assigned_blocks)
    {
        local_results.emplace_back(
            compute_metrics(*block)
        );
    }

    return local_results;
}

void compute_all_metrics_parallel(
    analytics& a,
    std::vector<StockBlock>& blocks,
    size_t count
)
{
    auto N = std::thread::hardware_concurrency();

    auto workers = distribute_work(blocks, N);

    std::vector<std::future<std::vector<Metrics>>> futures;

    futures.reserve(N);

    for (const auto& worker : workers)
    {
        futures.emplace_back(

            std::async(
                std::launch::async,
                process_worker,
                std::cref(worker)
            )
        );
    }

    for (auto& future : futures)
    {
        auto local_results = future.get();

        for (const auto& metrics : local_results)
        {
            a.add_result(metrics);
        }
    }
}