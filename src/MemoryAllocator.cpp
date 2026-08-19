#include "../h/MemoryAllocator.hpp"
#include "../h/printing.hpp"

FreeBlock* MemoryAllocator::freeList = nullptr;

void MemoryAllocator::init () {
    size_t start = ((size_t)HEAP_START_ADDR + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE * MEM_BLOCK_SIZE;
    freeList = (FreeBlock*)start;
    size_t totalBytes = (char*)HEAP_END_ADDR - (char*)start;
    freeList->size = totalBytes / MEM_BLOCK_SIZE - 1;
    freeList->next = nullptr;
    freeList->prev = nullptr;
}

// 2. zadatak, drugi kolokvijum, septembar 2015.
int MemoryAllocator::memFree(void* address) {
    if (!address) return -1;

    OccupiedBlock* header = (OccupiedBlock*)address - 1;
    size_t size = header->size;

    // Find the place where to insert the new free segment (just after the current):
    FreeBlock* current = nullptr;
    if (!freeList || address < (char*)freeList)
        current = nullptr; // insert as first
    else {
        for (current = freeList; current->next != nullptr && address > (char*)(current->next);
             current = current->next) {}
    }

    // Insert the new segment after current:
    FreeBlock* newSeg = (FreeBlock*)header;
    newSeg->size = size;
    newSeg->prev = current;
    if (current) newSeg->next = current->next;
    else newSeg->next = freeList;
    if (newSeg->next) newSeg->next->prev = newSeg;
    if (current) current->next = newSeg;
    else freeList = newSeg;

    // Try to merge with the previous and next segments:
    tryToJoin(newSeg);
    tryToJoin(current);
    return 0;
}

// Helper: Try to join current with the current->next free segment:
void MemoryAllocator::tryToJoin(FreeBlock* current) {
    if (!current) return;
    if (current->next && (char*)current + (current->size + 1) * MEM_BLOCK_SIZE == (char*)(current->next)) {
        // Remove the current->next segment:
        current->size += current->next->size + 1;
        current->next = current->next->next;
        if (current->next) current->next->prev = current;
    }
}

// 1. zadatak, kolokvijum, avgust 2021.
void* MemoryAllocator::memAlloc(size_t size) {
    if (size == 0) return nullptr; // Exception

    // Try to find an existing free block in the list (first fit):
    FreeBlock* block = freeList;
    for (; block != nullptr; block = block->next) {
        if (block->size >= size) break;
    }

    // No free memory
    if (block == nullptr) return nullptr;

    // Allocate the requested block:
    size_t remainingBlocks = block->size - size;
    OccupiedBlock* newBlock = (OccupiedBlock*)block;
    newBlock -> size = size;
    if (remainingBlocks > 0) {
        // A fragment remains
        FreeBlock* next = block -> next;
        FreeBlock* prev = block -> prev;
        block = (FreeBlock*)((char*)block + (size + 1) * MEM_BLOCK_SIZE);
        block->size = remainingBlocks - 1;
        block->next = next;
        if (next) {
            next->prev = block;
        }
        block->prev = prev;
        if (prev) {
            prev->next = block;
        }
        else freeList = block;
    }
    else {
        // No remaining fragment, allocate the entire block
        if (block->prev) block->prev->next = block->next;
        else freeList = block->next;
        if (block->next) block->next->prev = block->prev;
    }
    return (void*)(newBlock + 1);
}