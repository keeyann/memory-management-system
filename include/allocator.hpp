#pragma once
#include <cstddef>

class PhysicalMemory;

class IAllocator {
public:
    virtual int allocate(PhysicalMemory &mem, size_t size) = 0;
    virtual ~IAllocator() {}
};

// allocator constructors:
IAllocator* create_first_fit();
IAllocator* create_best_fit();
IAllocator* create_worst_fit();
