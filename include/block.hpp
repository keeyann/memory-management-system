#pragma once
#include <cstddef>

struct Block
{
    size_t start;
    size_t size;
    bool free;
    int id;
    size_t request; // store original requested size

    Block(size_t s, size_t sz, bool f, int i, size_t rq = 0)
        : start(s), size(sz), free(f), id(i), request(rq) {}
};
