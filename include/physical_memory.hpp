#pragma once

#include <vector>
#include <cstddef>
#include "block.hpp"

class PhysicalMemory
{
public:
    PhysicalMemory(size_t total_size);
    int allocate(size_t req_size);
    bool free_block(int block_id);
    void dump() const;
    void stats() const;
    int allocate_at(size_t index, size_t req_size);

    std::vector<Block>& get_blocks() { return blocks; }

private:
    size_t total;
    int next_id;
    std::vector<Block> blocks;
    static const size_t ALIGN = 8;
    size_t used_memory = 0;
    size_t internal_frag = 0;
    int success_allocs = 0;
    int failed_allocs  = 0;
};

