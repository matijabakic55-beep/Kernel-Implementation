#include "../h/Sleeper.hpp"
#include "../h/TCB.hpp"

TCB* Sleeper::head = nullptr;

// called on every timer tick
void Sleeper::tick() {
    if (head == nullptr) return;
    if (head->sleepTime > 0) head->sleepTime--;
    while (head != nullptr && head->sleepTime == 0) {
        TCB* first = head;
        head = head->nextSleep;
        first->setBlocked(false);
        first->nextSleep = nullptr;
        Scheduler::put(first);
    }
}

// insert running thread into the sleeping list
void Sleeper::sleep(uint64 sleep) {
    TCB* sleepingThread = TCB::running;
    TCB* current = head;
    TCB* prev = nullptr;
    uint64 relativeSleep = sleep;
    while (current != nullptr && current->sleepTime <= relativeSleep) {
        relativeSleep -= current->sleepTime;
        prev = current;
        current = current->nextSleep;
    }
    sleepingThread->sleepTime = relativeSleep;
    if (current != nullptr) current->sleepTime -= relativeSleep;
    sleepingThread->nextSleep = current;
    if (prev == nullptr) head = sleepingThread;
    else prev->nextSleep = sleepingThread;
    sleepingThread->setBlocked(true);
    TCB::dispatch();
}