#include <iostream>
#include <sstream>
#include <string>

#include "../include/physical_memory.hpp"
#include "../include/allocator.hpp"
#include "../include/buddy.hpp"
#include "../include/cache.hpp"

using namespace std;

int main()
{
    PhysicalMemory* memory = nullptr;
    IAllocator* allocator = nullptr;
    BuddySystem* buddy = nullptr;

    Cache* L1 = nullptr;
    Cache* L2 = nullptr;

    string current_mode = "none";

    cout << "Memory Simulator Ready\n";

    while (true)
    {
        cout << "> ";
        string command_line;
        getline(cin, command_line);
        if(command_line.empty()) continue;

        stringstream ss(command_line);
        string cmd;
        ss >> cmd;

        if (cmd == "exit")
            break;

        // ================= INIT =================
        if (cmd == "init")
        {
            size_t size;
            ss >> size;

            if(memory) delete memory;
            if(buddy) delete buddy;

            memory = new PhysicalMemory(size);

            size_t p = 1;
            while(p < size) p <<= 1;
            buddy = new BuddySystem(p);

            cout << "Memory initialized: " << size << " bytes\n";
            continue;
        }

        // ================= SET ALLOCATOR =================
        if (cmd == "set")
        {
            string type;
            ss >> type;
            current_mode = type;

            if(allocator) { delete allocator; allocator = nullptr; }

            if(type == "first_fit")
            {
                allocator = create_first_fit();
                cout << "Allocator selected: first_fit\n";
            }
            else if(type == "best_fit")
            {
                allocator = create_best_fit();
                cout << "Allocator selected: best_fit\n";
            }
            else if(type == "worst_fit")
            {
                allocator = create_worst_fit();
                cout << "Allocator selected: worst_fit\n";
            }
            else if(type == "buddy")
            {
                cout << "Buddy allocator selected.\n";
            }
            else
            {
                cout << "Invalid allocator type\n";
                current_mode = "none";
            }
            continue;
        }

        // ================= MALLOC =================
        if (cmd == "malloc")
        {
            size_t size;
            ss >> size;

            if(current_mode == "none")
            {
                cout << "Error: choose allocator using 'set'\n";
                continue;
            }

            if(current_mode == "buddy")
            {
                int id = buddy->allocate(size);
                cout << (id == -1 ? "Allocation failed\n"
                                  : "Buddy allocated id=" + to_string(id) + "\n");
                continue;
            }

            int id = allocator->allocate(*memory, size);
            cout << (id == -1 ? "Allocation failed\n"
                              : "Allocated block id=" + to_string(id) + "\n");
            continue;
        }

        // ================= FREE =================
        if(cmd == "free")
        {
            int id;
            ss >> id;

            if(current_mode == "buddy")
            {
                cout << (buddy->free_block(id) ? "Block freed\n" : "Invalid block id\n");
                continue;
            }

            cout << (memory->free_block(id) ? "Block freed\n" : "Invalid ID\n");
            continue;
        }

        // ================= DUMP =================
        if (cmd == "dump")
        {
            if(current_mode == "buddy") buddy->dump();
            else memory->dump();
            continue;
        }

        // ================= STATS =================
        if(cmd == "stats")
        {
            if(current_mode == "buddy") buddy->stats();
            else memory->stats();
            continue;
        }

        // ================= CACHE INIT =================
        if(cmd == "cache_init")
        {
            size_t s1,s2,b,a;
            ss >> s1 >> s2 >> b >> a;

            if(L1) delete L1;
            if(L2) delete L2;

            L1 = new Cache(s1,b,a);
            L2 = new Cache(s2,b,a);

            cout << "Cache initialized (assoc=" << a << ")\n";
            continue;
        }

        // ================= CACHE READ (FIXED) =================
        if(cmd == "read")
        {
            int id;
            size_t offset;
            ss >> id >> offset;

            bool found = false;
            size_t address = 0;

            for(auto &blk : memory->get_blocks())
            {
                if(!blk.free && blk.id == id)
                {
                    if(offset >= blk.size)
                    {
                        cout << "Offset out of range\n";
                        found = true;
                        break;
                    }
                    address = blk.start + offset;
                    found = true;
                    break;
                }
            }

            if(!found)
            {
                cout << "Invalid block id\n";
                continue;
            }

            cout << "Accessing ID=" << id
                 << " Offset=" << offset
                 << " (address=" << address << ")\n";

            bool hit;

            // L1 demand access
            if(L1 && L1->access(address, hit, true) && hit)
            {
                cout << "→ L1 HIT\n";
            }
            else
            {
                // L2 demand access
                if(L2 && L2->access(address, hit, true) && hit)
                {
                    cout << "→ L2 HIT\n";

                    // promote to L1 (no stats)
                    bool dummy;
                    L1->access(address, dummy, false);
                }
                else
                {
                    cout << "→ MAIN MEMORY\n";

                    // fill L2 then L1 (no stats)
                    bool dummy;
                    L2->access(address, dummy, false);
                    L1->access(address, dummy, false);
                }
            }
            continue;
        }

        // ================= CACHE STATS =================
        if(cmd == "cache_stats")
        {
            cout << "--- L1 CACHE ---\n";
            if(L1) L1->stats();
            else cout << "Not initialized\n";

            cout << "--- L2 CACHE ---\n";
            if(L2) L2->stats();
            else cout << "Not initialized\n";
            continue;
        }

        cout << "Unknown command\n";
    }

    if(memory) delete memory;
    if(allocator) delete allocator;
    if(buddy) delete buddy;
    if(L1) delete L1;
    if(L2) delete L2;

    return 0;
}
