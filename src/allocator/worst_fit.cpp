#include "../../include/physical_memory.hpp"
#include "../../include/allocator.hpp"

class WorstFitAllocator : public IAllocator
{
public:
    int allocate(PhysicalMemory &mem, size_t req)
    {
        auto &blocks = mem.get_blocks();

        size_t worst = -1;
        size_t worst_size = 0;

        for(size_t i = 0; i < blocks.size(); i++)
        {
            if(blocks[i].free && blocks[i].size >= req)
            {
                if(blocks[i].size > worst_size)
                {
                    worst_size = blocks[i].size;
                    worst = i;
                }
            }
        }

        if(worst == (size_t)-1)
            return -1;

        return mem.allocate_at(worst, req);
    }
};

IAllocator* create_worst_fit()
{
    return new WorstFitAllocator();
}
