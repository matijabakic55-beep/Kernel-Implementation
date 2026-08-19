// Vezbe 7 (Projeka - Asinhrona promena konteksta)

#include "../h/Riscv.hpp"
#include "../lib/hw.h"
#include "../h/MemoryAllocator.hpp"
#include "../h/TCB.hpp"
#include "../h/Cons.hpp"
#include "../h/printing.hpp"
#include "../h/Sem.hpp"
#include "../h/Sleeper.hpp"

void Riscv::restoreStatus() {
    __asm__ volatile("csrw sepc, ra");
    __asm__ volatile("sret");
}

using Body = void(*) (void*);

void handleSupervisorTrap(uint64* regs) {
    uint64 volatile scause, code, argument1, argument2, argument3, argument4;
    uint64 volatile ret = 0;
    scause = Riscv::r_scause();
    code = regs[10];
    argument1 = regs[11];
    argument2 = regs[12];
    argument3 = regs[13];
    argument4 = regs[14];

    if (scause & (1ULL << 63)) {
        // Interrupt
        switch (scause & 0xF) {
            case 1:
                // Timer
                Riscv::mc_sip(Riscv::SIP_SSIP);
                Sleeper::tick();
                TCB::timeSliceCounter++;
                if (TCB::timeSliceCounter >= TCB::running->timeSlice) {
                    uint64 volatile sepc = Riscv::r_sepc();
                    uint64 volatile sstatus = Riscv::r_sstatus();
                    TCB::timeSliceCounter = 0;
                    TCB::dispatch();
                    Riscv::w_sepc(sepc);
                    Riscv::w_sstatus(sstatus);
                }
                break;
            case 9: {
                // Console
                int irq = plic_claim();
                if (irq == CONSOLE_IRQ) Cons::getInstance().consoleHandler();
                plic_complete(irq);
                break;
            }
            default:
                // Unexcpected Error
                Riscv::fault(scause);
        }
    }
    else {
        // Exception/Ecall
        uint64 volatile sepc = Riscv::r_sepc() + 4;
        uint64 volatile sstatus = Riscv::r_sstatus();
        switch (scause) {
            case 8:
            case 9: {
                switch (code) {
                    case 0x01:
                        ret = (uint64)MemoryAllocator::memAlloc((size_t)argument1);
                        break;
                    case 0x02:
                        ret = (uint64)MemoryAllocator::memFree((void*)argument1);
                        break;
                    case 0x11: {
                        TCB **thread = (TCB**)argument1;
                        Body volatile body = (Body)argument2;
                        void*  volatile arg = (void*)argument3;
                        void*  volatile stack = (void*)argument4;
                        *thread = TCB::createTCB(body, stack, arg);
                        if (*thread == nullptr) ret = -1;
                        break;
                    }
                    case 0x12: {
                        ret = TCB::exit();
                        break;
                    }
                    case 0x13:
                        TCB::timeSliceCounter = 0;
                        TCB::dispatch();
                        break;
                    case 0x21: {
                        Sem** sem = (Sem**)argument1;
                        unsigned init = (unsigned)argument2;
                        *sem = Sem::createSem(init);
                        break;
                    }
                    case 0x22: {
                        Sem* sem = (Sem*)argument1;
                        sem->close();
                        delete sem;
                        break;
                    }
                    case 0x23: {
                        Sem* sem = (Sem*)argument1;
                        ret = sem->wait(1);
                        break;
                    }
                    case 0x24: {
                        Sem* sem = (Sem*)argument1;
                        ret = sem->signal(1);
                        break;
                    }
                    case 0x25: {
                        Sem* sem = (Sem*)argument1;
                        unsigned n = (unsigned)argument2;
                        ret = sem->wait((int)n);
                        break;
                    }
                    case 0x26: {
                        Sem* sem = (Sem*)argument1;
                        unsigned n = (unsigned)argument2;
                        ret = sem->signal((int)n);
                        break;
                    }
                    case 0x31: {
                        time_t time = (time_t)argument1;
                        Sleeper::sleep(time);
                        ret = 0;
                        break;
                    }
                    case 0x41: {
                        ret = Cons::getInstance().getc();
                        break;
                    }
                    case 0x42: {
                        char volatile c = (char)argument1;
                        Cons::getInstance().putc(c);
                        break;
                    }
                    default:
                        // Unexpected Error
                        Riscv::fault(scause);
                }
                regs[10] = ret;
                Riscv::w_sepc(sepc);
                Riscv::w_sstatus(sstatus);
                break;
            }
            default:
                // Unexpected Error
                Riscv::fault(scause);
        }
    }
}

void Riscv::fault(uint64 scause) {
    printString("Scause = ");
    printInt(scause, 10, 0);
    printString("\n");
    while (true);
}