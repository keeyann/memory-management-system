#include "../../include/cache.hpp"
#include <iostream>

using namespace std;

Cache::Cache(size_t cache_size, size_t blk, size_t assoc)
{
    block_size = blk;
    associativity = assoc;

    size_t num_blocks = cache_size / block_size;
    num_sets = (num_blocks / associativity > 0) ? (num_blocks / associativity) : 1;

    sets.resize(num_sets, vector<CacheLine>(associativity));
    fifo_order.resize(num_sets);

    hits = 0;
    misses = 0;
}

bool Cache::access(size_t address, bool &hit_out, bool count_stats)
{
    size_t block_number = address / block_size;
    size_t set_id = block_number % num_sets;
    size_t tag = block_number / num_sets;

    // -------- HIT CHECK --------
    for(size_t i = 0; i < associativity; i++)
    {
        CacheLine &line = sets[set_id][i];
        if(line.valid && line.tag == tag)
        {
            if(count_stats) hits++;
            hit_out = true;
            return true;
        }
    }

    // -------- MISS --------
    if(count_stats) misses++;
    hit_out = false;

    // -------- EMPTY SLOT --------
    for(size_t i = 0; i < associativity; i++)
    {
        CacheLine &line = sets[set_id][i];
        if(!line.valid)
        {
            line.valid = true;
            line.tag = tag;
            fifo_order[set_id].push(i);
            return false;
        }
    }

    // -------- FIFO EVICTION --------
    int victim = fifo_order[set_id].front();
    fifo_order[set_id].pop();

    sets[set_id][victim].tag = tag;
    sets[set_id][victim].valid = true;
    fifo_order[set_id].push(victim);

    return false;
}

void Cache::stats() const
{
    size_t total = hits + misses;
    double rate = total ? (double)hits / total * 100 : 0;

    cout << "Hits: " << hits << "\n";
    cout << "Misses: " << misses << "\n";
    cout << "Hit Rate: " << rate << "%\n";
}
