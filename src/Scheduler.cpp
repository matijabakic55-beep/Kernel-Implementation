// Vezbe 7 (Projekat - Sinhrona promena konteksta)

#include "../h/Scheduler.hpp"
#include "../h/TCB.hpp"

TCB* Scheduler::head = nullptr;
TCB* Scheduler::tail = nullptr;

// Take Thread from the Scheduler
TCB* Scheduler::get() {
    if (!head) return nullptr;
    TCB* elem = head;
    head = head->nextInScheduler;
    if (!head) tail = nullptr;
    else head->prevInScheduler = nullptr;
    elem->nextInScheduler = nullptr;
    elem->prevInScheduler = nullptr;
    return elem;
}

// Put Thread in the Scheduler
void Scheduler::put(TCB* tcb) {
    if (tcb->nextInScheduler != nullptr && tcb->prevInScheduler != nullptr) return;
    if (tail) {
        tail->nextInScheduler = tcb;
        tcb->prevInScheduler = tail;
        tail = tcb;
    }
    else head = tail = tcb;
}