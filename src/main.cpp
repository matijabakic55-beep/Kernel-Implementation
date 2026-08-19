#include "../h/TCB.hpp"
#include "../h/printing.hpp"
#include "../h/Riscv.hpp"
#include "../h/syscall_c.hpp"
#include "../h/MemoryAllocator.hpp"

extern "C" void supervisorTrap();

extern void userMain();

void wrapperTest(void* arg) {
    userMain();
}

int main() {
    Riscv::w_stvec((uint64)&supervisorTrap);
    MemoryAllocator::init();
    TCB* main;
    thread_create(&main, nullptr, nullptr);
    TCB::running = main;
    TCB* user;
    thread_create(&user, wrapperTest, nullptr);
    Riscv::ms_sstatus(Riscv::SSTATUS_SIE);
    while(!(user->isFinished())) thread_dispatch();
    printString("Finished\n");
    asm volatile("li t0, 0x5555");
    asm volatile("li t1, 0x100000");
    asm volatile("sw t0, 0(t1)");
    return 0;
}
