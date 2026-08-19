#include "../h/Sem.hpp"
#include "../h/TCB.hpp"
#include "../h/Scheduler.hpp"

Sem* Sem::createSem(unsigned init) {
    return new Sem(init);
}

Sem::Sem(unsigned init) {
    value = int(init);
    closed = false;
}

Sem::~Sem() {
    close();
}

int Sem::wait(int n) {
    if (value >= n) {
        value -= n;
        return 0;
    }
    TCB* current = TCB::running;
    current->setRequested(n);
    current->setBlocked(true);
    if (blockedTail) {
        blockedTail->nextInSem = current;
        blockedTail = current;
    }
    else blockedTail = blockedHead = current;
    current->nextInSem = nullptr;
    TCB::dispatch();
    if (current->isSemClosed()) {
        current->setBlocked(false);
        return -1;
    }
    return 0;
}

int Sem::signal(int n) {
    value += n;
    while (true) {
        TCB *first = blockedHead;
        if (first == nullptr) break;
        if (first->requested > value) break;
        blockedHead = blockedHead->nextInSem;
        if (!blockedHead) blockedTail = nullptr;
        first->nextInSem = nullptr;
        value -= first->requested;
        first -> setBlocked(false);
        Scheduler::put(first);
    }
    return 0;
}

void Sem::close() {
    closed = true;
    TCB* t;
    while (blockedHead != nullptr) {
        t = blockedHead;
        blockedHead = blockedHead->nextInSem;
        t->nextInSem = nullptr;
        t->setSemClosed(true);
        t->setBlocked(false);
        Scheduler::put(t);
    }
    blockedTail = nullptr;
}