// Vezbe 7 (Projeka - Asinhrona promena konteksta)

#include "../h/TCB.hpp"
#include "../h/Riscv.hpp"
#include "../h/syscall_c.hpp"

extern "C" void contextSwitch(Context* oldContext, Context* newContext);

TCB *TCB::running = nullptr;
uint64 TCB::timeSliceCounter = 0;
TCB *TCB::idle = nullptr;
uint64 TCB::idCounter = 0;

void idleBody(void*) {
    while (true) thread_dispatch();
}

void TCB::yield() {
    thread_dispatch();
}

void TCB::dispatch() {
    TCB* old = running;
    Context *oldContext = &old->context;
    if (!old -> isFinished() && !old->isBlocked()) Scheduler::put(old);
    else if (old ->isFinished()) delete old;
    running = Scheduler::get();
    TCB::timeSliceCounter = 0;
    if (!running) {
        if (!idle) thread_create(&idle, &idleBody, nullptr);
        running = idle;
    }
    contextSwitch(oldContext, &running->context);
}

TCB* TCB::createTCB(Body body, void* stack, void* argument) {
    return new TCB(body, DEFAULT_TIME_SLICE, stack, argument);
}

int TCB::exit() {
    if (running == nullptr || running->body == nullptr) return -1;
    running->setFinished(true);
    TCB::yield();
    return 0;
}

void TCB::threadWrapper() {
    if (running->body != nullptr) Riscv::mc_sstatus(Riscv::SSTATUS_SPP);
    Riscv::restoreStatus();
    running->body(running->argument);
    running->setFinished(true);
    thread_exit();
}