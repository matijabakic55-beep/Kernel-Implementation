#ifndef PROJECT_BASE_SEMAPHORE_HPP
#define PROJECT_BASE_SEMAPHORE_HPP

#include "../lib/hw.h"
#include "../h/MemoryAllocator.hpp"

class TCB;

class Sem {
public:
    static Sem* createSem(unsigned init);
    int wait(int n);
    int signal(int n);
    void close();
    ~Sem();

    static void* operator new(size_t size) {
        return MemoryAllocator::memAlloc((size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE);
    }

    static void* operator new[](size_t size) {
        return MemoryAllocator::memAlloc((size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE);
    }

    static void operator delete(void* p) {
        MemoryAllocator::memFree(p);
    }

    static void operator delete[](void* p) {
        MemoryAllocator::memFree(p);
    }

private:
    Sem(unsigned init);
    bool closed = false;
    int value;
    TCB* blockedHead = nullptr;
    TCB* blockedTail = nullptr;
    friend class Riscv;
};

#endif //PROJECT_BASE_SEMAPHORE_HPP