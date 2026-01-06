#include "../../include/physical_memory.hpp"
#include "../../include/allocator.hpp"
#include <limits>

class BestFitAllocator : public IAllocator
{
public:
    int allocate(PhysicalMemory &mem, size_t req)
    {
        auto &blocks = mem.get_blocks();

        size_t best = -1;
        size_t best_size = std::numeric_limits<size_t>::max();

        for(size_t i = 0; i < blocks.size(); i++)
        {
            if(blocks[i].free && blocks[i].size >= req)
            {
                if(blocks[i].size < best_size)
                {
                    best_size = blocks[i].size;
                    best = i;
                }
            }
        }

        if(best == (size_t)-1)
            return -1;

        return mem.allocate_at(best, req);
    }
};

IAllocator* create_best_fit()
{
    return new BestFitAllocator();
}
