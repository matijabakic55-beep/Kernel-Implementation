// Vezbe 7 (Projeka - Asinhrona promena konteksta)

#ifndef PROJECT_BASE_TCB_HPP
#define PROJECT_BASE_TCB_HPP

#include "../lib/hw.h"
#include "../h/Scheduler.hpp"
#include "MemoryAllocator.hpp"

class Riscv;

struct Context {
    uint64 ra;
    uint64 sp;
};

extern "C" void contextSwitch(Context* oldC, Context* newC);
extern "C" void handleSupervisorTrap(uint64* smth);

class TCB {
public:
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

    using Body = void(*) (void*);
    static TCB* createTCB(Body body, void* stack, void* argument);
    ~TCB() {MemoryAllocator::memFree(stack);}

    bool isFinished() const {return finished;}
    void setFinished(bool finished) {TCB::finished = finished;}

    bool isBlocked() const {return blocked;}
    void setBlocked(bool blocked) {TCB::blocked = blocked;}

    bool isSemClosed() const {return semClosed;}
    void setSemClosed(bool semClosed) {TCB::semClosed = semClosed;}

    int getRequested() const {return requested;}
    void setRequested(int requested) {TCB::requested = requested;}

    uint64 getId() const { return id; }

    static int exit();
    static void yield();
    static TCB* running;

private:
    // Thread Control Block
    TCB(Body body, uint64 time, void *stackStart, void *argument) :
    body(body),
    argument(argument),
    stack(body != nullptr ? (char*)stackStart : nullptr),
    context ({
        body != nullptr ? (uint64)&threadWrapper : 0,
        this->stack != nullptr ? (uint64)&this->stack[DEFAULT_STACK_SIZE] : 0}),
    finished(false),
    timeSlice(time),
    id(idCounter++)
    {
        if (body != nullptr) Scheduler::put(this);
    };

    Body body;
    void* argument;
    char* stack;
    Context context;
    bool volatile finished;
    uint64 timeSlice;
    static uint64 timeSliceCounter;
    TCB* nextInScheduler = nullptr;
    TCB* prevInScheduler = nullptr;
    TCB* nextSleep = nullptr;
    uint64 sleepTime = 0;
    TCB* nextInSem = nullptr;
    int requested = 1;
    bool blocked = false;
    bool semClosed = false;
    friend class Riscv;
    friend class Sem;
    friend class Scheduler;
    friend class Sleeper;
    friend void handleSupervisorTrap(uint64* smth);
    static void dispatch();
    static void threadWrapper();
    static TCB* idle;
    uint64 id;
    static uint64 idCounter;
};

#endif //PROJECT_BASE_TCB_HPP