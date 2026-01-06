#pragma once
#include <vector>
#include <queue>
#include <cstddef>

struct CacheLine
{
    bool valid;
    size_t tag;
    CacheLine() : valid(false), tag(0) {}
};

class Cache
{
public:
    Cache(size_t cache_size, size_t blk, size_t assoc);
    bool access(size_t address, bool &hit_out, bool count_stats = true);

    void stats() const;

private:
    size_t block_size;
    size_t num_sets;
    size_t associativity;

    size_t hits = 0;
    size_t misses = 0;

    std::vector<std::vector<CacheLine>> sets;
    std::vector<std::queue<int>> fifo_order;
};
