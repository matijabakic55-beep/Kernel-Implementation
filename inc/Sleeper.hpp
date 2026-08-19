#ifndef PROJECT_BASE_SLEEPER_HPP
#define PROJECT_BASE_SLEEPER_HPP

#include "../lib/hw.h"

class TCB;

class Sleeper {
public:
    static void sleep(uint64 time);
    static void tick();
private:
    static TCB* head;
};

#endif //PROJECT_BASE_SLEEPER_HPP