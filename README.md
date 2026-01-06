# Memory Management Simulator

## Overview

This project implements a command-line Memory Management Simulator that models key operating system concepts such as dynamic memory allocation strategies, buddy system allocation, and a two-level cache hierarchy.

The simulator allows interactive allocation, deallocation, inspection of memory state, and analysis of cache behavior. The project focuses on correctness and clarity rather than real OS integration.

## Features

### Physical Memory Simulation

- Contiguous physical memory model
- Variable-sized memory blocks
- Each block maintains:
  - start address
  - size
  - allocation status
  - unique block ID
- Adjacent free blocks are coalesced during deallocation

### Allocation Strategies

- First Fit
- Best Fit
- Worst Fit
- Block splitting during allocation
- Coalescing of adjacent free blocks
- Graceful allocation failure handling

### Buddy System Allocator

- Memory size rounded to nearest power of two
- Allocation requests rounded to power-of-two sizes
- Recursive block splitting
- Buddy block coalescing on free

### Cache Hierarchy Simulation

- Two-level cache hierarchy:
  - L1 Cache
  - L2 Cache
- Configurable cache size, block size, and associativity
- FIFO replacement policy
- Per-level hit and miss statistics
- Correct access flow: L1 → L2 → Main Memory
- Internal cache fills and promotions do not affect demand statistics

## Project Directory Structure

```
memory-simulator/
├── include/
│   ├── allocator.hpp
│   ├── physical_memory.hpp
│   ├── buddy.hpp
│   ├── cache.hpp
│   └── block.hpp
│
├── src/
│   ├── allocator/
│   │   ├── first_fit.cpp
│   │   ├── best_fit.cpp
│   │   ├── worst_fit.cpp
│   │   └── physical_memory.cpp
│   ├── buddy/
│   │   └── buddy.cpp
│   │
│   ├── cache/
│   │   └── cache.cpp
│   │
│   └── main.cpp
│
├── Makefile
└── README.md
```

## Build Instructions

### Requirements

- C++17 compatible compiler (GCC recommended)
- GNU Make

### Build

```bash
make
```

### Clean Build Files

```bash
make clean
```

## Running the Simulator

```bash
./memsim
```

## Supported Commands

### Memory Management

```text
init <size>
set <first_fit | best_fit | worst_fit | buddy>
malloc <size>
free <block_id>
dump
stats
```

### Cache Simulation

```text
cache_init <L1_size> <L2_size> <block_size> <associativity>
read <block_id> <offset>
cache_stats
```

### Exit

```text
exit
```

## Example Usage

```text
init 1024
set first_fit
malloc 100
malloc 200
dump
free 1
dump
```

Cache example:

```text
cache_init 64 256 16 1
read 1 0
read 1 0
cache_stats
```

## Limitations

- No virtual memory or paging
- No concurrency or multithreading
- Cache latency is not cycle-accurate
- FIFO is the only cache replacement policy
- Educational simulation only

## Status

Completed and tested
