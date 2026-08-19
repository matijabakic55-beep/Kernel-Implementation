// Vezbe 7 (Projekat - Sinhrona promena konteksta)

#ifndef PROJECT_BASE_SCHEDULER_HPP
#define PROJECT_BASE_SCHEDULER_HPP

class TCB;

// Queue of ready Threads
class Scheduler {
public:
    static TCB* get();
    static void put(TCB* tcb);

private:
    static TCB* head;
    static TCB* tail;
};

#endif //PROJECT_BASE_SCHEDULER_HPP
