#include "../../include/buddy.hpp"
#include <iostream>
#include <algorithm>
#include <cmath>

using namespace std;

// ======================================================
// Constructor: initialize buddy allocator
// ======================================================
BuddySystem::BuddySystem(size_t size)
{
    total_size = size;
    max_level = log2(size);

    free_lists.resize(max_level + 1);

    // Entire memory is one big free block
    free_lists[0].push_back(0);
}


// ======================================================
// Get block size for a given level
// ======================================================
size_t BuddySystem::get_block(int level) const
{
    return total_size >> level;
}


// ======================================================
// Round request to nearest power of two level
// ======================================================
int BuddySystem::get_level(size_t req) const
{
    // first round up req to next power-of-two
    size_t need = 1;
    while(need < req)
        need <<= 1;

    // now find level where block size == need
    int level = 0;
    size_t blk = total_size;

    while(blk > need)
    {
        blk >>= 1;
        level++;
    }

    return level;
}


// ======================================================
// Split large block down to required level
// ======================================================
void BuddySystem::split(int from, int to)
{
    for(int lvl = from; lvl < to; lvl++)
    {
        if(free_lists[lvl].empty())
            return;

        size_t addr = free_lists[lvl].back();
        free_lists[lvl].pop_back();

        size_t bsize = get_block(lvl);
        size_t half  = bsize >> 1;

        // push right first, left second → so left is popped first
        free_lists[lvl + 1].push_back(addr + half);
        free_lists[lvl + 1].push_back(addr);
    }
}


// ======================================================
// Allocating memory using buddy strategy
// ======================================================
int BuddySystem::allocate(size_t req)
{
    int need = get_level(req);

    // find nearest available ancestor level
    int lvl = need;
    while(lvl >= 0 && free_lists[lvl].empty())
        lvl--;

    if(lvl < 0)
        return -1;

    // split upper block down to needed level
    if(lvl != need)
        split(lvl, need);

    size_t addr = free_lists[need].back();
    free_lists[need].pop_back();

    block_size_for_id.push_back(get_block(need));
    address_for_id.push_back(addr);

    return next_id++;
}


// ======================================================
// Free block and try merging upwards
// ======================================================
bool BuddySystem::free_block(int id)
{
    if(id <= 0 || id > (int)block_size_for_id.size())
        return false;

    size_t size = block_size_for_id[id-1];
    size_t addr = address_for_id[id-1];

    int level = get_level(size);

    free_lists[level].push_back(addr);

    try_merge(level, addr);

    return true;
}


// ======================================================
// Recursive merge routine
// ======================================================
void BuddySystem::try_merge(int level, size_t addr)
{
    if(level == 0)
        return;

    size_t blk = get_block(level);
    size_t buddy = addr ^ blk;

    auto &vec = free_lists[level];

    auto it = find(vec.begin(), vec.end(), buddy);
    if(it == vec.end())
        return; // buddy not free → stop

    vec.erase(it);

    vec.erase(find(vec.begin(), vec.end(), addr));

    free_lists[level - 1].push_back(min(addr, buddy));

    try_merge(level - 1, min(addr, buddy));
}



// ======================================================
// Dump buddy structure
// ======================================================
void BuddySystem::dump() const
{
    cout << "\n--- BUDDY SYSTEM STATE ---\n";

    for(int lvl = 0; lvl <= max_level; lvl++)
    {
        if(free_lists[lvl].empty())
            continue;

        cout << "Level " << lvl 
             << " (block=" << get_block(lvl) 
             << "): ";

        for(auto a : free_lists[lvl])
            cout << a << " ";

        cout << endl;
    }

    cout << "-------------------------\n";
}


// ======================================================
// Stats — not required by doc
// ======================================================
void BuddySystem::stats() const
{
    cout << "Buddy system does not track fragmentation stats.\n";
}
