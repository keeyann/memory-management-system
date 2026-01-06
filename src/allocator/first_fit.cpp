#include "../../include/physical_memory.hpp"
#include "../../include/allocator.hpp"

class FirstFitAllocator : public IAllocator
{
public:
    int allocate(PhysicalMemory &mem, size_t req)
    {
        auto &blocks = mem.get_blocks();

        for(size_t i = 0; i < blocks.size(); i++)
        {
            if(blocks[i].free && blocks[i].size >= req)
                return mem.allocate_at(i, req);
        }

        return -1;
    }
};

IAllocator* create_first_fit()
{
    return new FirstFitAllocator();
}
