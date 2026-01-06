#pragma once
#include <vector>
#include <cmath>

class BuddySystem
{
public:
    BuddySystem(size_t size);

    int allocate(size_t req);
    bool free_block(int id);

    void dump() const;
    void stats() const;

private:
    size_t total_size;
    int max_level;

    std::vector<std::vector<size_t>> free_lists;

    std::vector<size_t> block_size_for_id;
    std::vector<size_t> address_for_id;

    size_t next_id = 1;

    size_t get_block(int level) const;
    int get_level(size_t req) const;
    void split(int from, int to);
    void try_merge(int level, size_t addr);
};
