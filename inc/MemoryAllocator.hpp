#ifndef PROJECT_BASE_MEMORYALLOCATOR_HPP
#define PROJECT_BASE_MEMORYALLOCATOR_HPP

#include "../lib/hw.h"

struct FreeBlock {
    size_t size;
    FreeBlock* prev;
    FreeBlock* next;
    char padding[MEM_BLOCK_SIZE - sizeof(size_t) - 2 * sizeof(FreeBlock*)];
};

struct OccupiedBlock {
    size_t size;
    char padding[MEM_BLOCK_SIZE - sizeof(size_t)];
};

class MemoryAllocator {
public:
    static void* memAlloc(size_t size);
    static int memFree(void* ptr);
    static void init();

private:
    static FreeBlock* freeList;
    static void tryToJoin(FreeBlock* block);
};

#endif //PROJECT_BASE_MEMORYALLOCATOR_HPP