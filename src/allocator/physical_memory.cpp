#include "../../include/physical_memory.hpp"
#include <iostream>

using namespace std;

PhysicalMemory::PhysicalMemory(size_t total_size)
{
    total = total_size;
    next_id = 1;

    blocks.push_back(Block(0, total_size, true, -1, 0));
}

int PhysicalMemory::allocate(size_t req_size)
{
    size_t actual = ((req_size + ALIGN - 1) / ALIGN) * ALIGN;

    for (size_t i = 0; i < blocks.size(); i++)
    {
        Block &blk = blocks[i];

        if (blk.free && blk.size >= actual)
        {
            // internal fragmentation produced by this allocation
            internal_frag += (actual - req_size);

            size_t remain = blk.size - actual;

            blk.free = false;
            blk.size = actual;
            blk.id = next_id;
            blk.request = req_size;

            used_memory += req_size;
            success_allocs++;

            if (remain > 0)
            {
                Block new_block(
                    blk.start + actual,
                    remain,
                    true,
                    -1,
                    0
                );

                blocks.insert(blocks.begin() + i + 1, new_block);
            }

            return next_id++;
        }
    }

    failed_allocs++;
    return -1;
}

bool PhysicalMemory::free_block(int block_id)
{
    for (size_t i = 0; i < blocks.size(); i++)
    {
        Block &blk = blocks[i];

        if (blk.id == block_id && !blk.free)
        {
            used_memory -= blk.request;
            internal_frag -= (blk.size - blk.request);

            blk.free = true;
            blk.id = -1;
            blk.request = 0;

            // merge adjacent free blocks
            for (size_t j = 0; j < blocks.size() - 1; j++)
            {
                if (blocks[j].free && blocks[j+1].free)
                {
                    blocks[j].size += blocks[j+1].size;
                    blocks.erase(blocks.begin() + j + 1);
                    j--;
                }
            }

            return true;
        }
    }

    return false;
}

void PhysicalMemory::dump() const
{
    cout << "\n--- PHYSICAL MEMORY STATE ---\n";

    for (auto &blk : blocks)
    {
        cout << "[" << blk.start << " - "
             << blk.start + blk.size - 1 << "] ";

        if (blk.free)
            cout << "FREE\n";
        else
            cout << "USED  (id=" << blk.id
                 << ", req=" << blk.request
                 << ", alloc=" << blk.size << ")\n";
    }

    cout << "-----------------------------\n\n";
}
int PhysicalMemory::allocate_at(size_t index, size_t req_size)
{
    size_t actual = ((req_size + ALIGN - 1) / ALIGN) * ALIGN;

    if(index >= blocks.size()) return -1;

    Block &blk = blocks[index];

    if(!blk.free || blk.size < actual)
        return -1;

    internal_frag += (actual - req_size);

    size_t remain = blk.size - actual;

    blk.free = false;
    blk.size = actual;
    blk.id = next_id;
    blk.request = req_size;

    used_memory += req_size;
    success_allocs++;

    if(remain > 0)
    {
        Block new_block(
            blk.start + actual,
            remain,
            true,
            -1,
            0
        );

        blocks.insert(blocks.begin() + index + 1, new_block);
    }

    return next_id++;
}

void PhysicalMemory::stats() const
{
    size_t free_mem = total - used_memory;

    int free_segments = 0;
    size_t largest_free = 0;
    size_t total_free = 0;

    for(size_t i = 0; i < blocks.size(); i++)
    {
        if(blocks[i].free)
        {
            free_segments++;
            total_free += blocks[i].size;
            if(blocks[i].size > largest_free)
                largest_free = blocks[i].size;
        }
    }

    double utilization = ((double)used_memory / total) * 100.0;

    double internal_percent = 0.0;
    if(total > 0)
        internal_percent = ((double)internal_frag / total) * 100.0;

    double external_percent = 0.0;
    if(free_segments > 1)
        external_percent = (100.0 * (free_segments - 1) / free_segments);

    cout << "\n====== MEMORY STATS ======\n";
    cout << "Total Memory:              " << total << "\n";
    cout << "Used Memory:               " << used_memory << "\n";
    cout << "Free Memory:               " << free_mem << "\n";

    cout << "Internal Fragmentation:    " << internal_frag << " bytes ("
         << internal_percent << "%)\n";

    cout << "External Fragments:        " << free_segments << " segments ("
         << external_percent << "%)\n";

    cout << "Allocation Successes:      " << success_allocs << "\n";
    cout << "Allocation Failures:       " << failed_allocs  << "\n";
    cout << "Memory Utilization:        " << utilization << "%\n";
    cout << "==========================\n\n";
}

