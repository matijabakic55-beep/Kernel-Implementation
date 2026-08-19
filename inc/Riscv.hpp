// Vezbe 7 (Projekat - Sinhrona promena konteksta)

#ifndef PROJECT_BASE_RISCV_HPP
#define PROJECT_BASE_RISCV_HPP
#include "../lib/hw.h"

extern "C" void supervisorTrap();
extern "C" void handleSupervisorTrap(uint64* smth);

class Riscv {
public:
    static uint64 r_scause();
    static void w_scause(uint64 scause);

    static uint64 r_sepc();
    static void w_sepc(uint64 sepc);

    static uint64 r_a0();
    static void w_a0(uint64 a0);

    static uint64 r_a1();
    static void w_a1(uint64 a1);

    static uint64 r_sstatus();
    static void w_sstatus(uint64 sstatus);
    static void ms_sstatus(uint64 mask);
    static void mc_sstatus(uint64 mask);

    static uint64 r_sip();
    static void w_sip(uint64 sip);
    static void ms_sip(uint64 mask);
    static void mc_sip(uint64 mask);

    static uint64 r_sie();
    static void w_sie(uint64 sie);
    static void ms_sie(uint64 mask);
    static void mc_sie(uint64 mask);

    static void w_stvec(uint64 stvec);

    enum BitMaskSstatus {
        SSTATUS_SIE = (1 << 1),
        SSTATUS_SPIE = (1 << 5),
        SSTATUS_SPP = (1 << 8),
    };

    enum BitMaskSip {
        SIP_SSIP = (1 << 1),
        SIP_STIP = (1 << 5),
        SIP_SEIP = (1 << 9),
    };

    enum BitMaskSie {
        SIE_SSIE = (1 << 1),
        SIE_STIE = (1 << 5),
        SIE_SEIE = (1 << 9),
    };

    static void restoreStatus();
    static void fault(uint64 scause);
};

inline uint64 Riscv::r_scause() {
    uint64 volatile scause;
    __asm__ __volatile__ ("csrr %[scause], scause" : [scause] "=r" (scause));
    return scause;
}

inline void Riscv::w_scause(uint64 scause) {
    __asm__ __volatile__ ("csrw scause, %[scause]" : : [scause] "r" (scause));
}

inline uint64 Riscv::r_sepc() {
    uint64 volatile sepc;
    __asm__ __volatile__ ("csrr %0, sepc" : "=r" (sepc));
    return sepc;
}

inline void Riscv::w_sepc(uint64 sepc) {
    __asm__ __volatile__ ("csrw sepc, %0" : : "r" (sepc));
}

inline uint64 Riscv::r_a0() {
    uint64 volatile a0;
    __asm__ __volatile__ ("mv %0, a0" : "=r" (a0));
    return a0;
}

inline void Riscv::w_a0(uint64 a0) {
    __asm__ __volatile__ ("mv a0, %0" : : "r" (a0));
}

inline uint64 Riscv::r_a1() {
    uint64 volatile a1;
    __asm__ __volatile__ ("mv %0, a1" : "=r" (a1));
    return a1;
}

inline void Riscv::w_a1(uint64 a1) {
    __asm__ __volatile__ ("mv a1, %0" : : "r" (a1));
}

inline uint64 Riscv::r_sstatus() {
    uint64 volatile sstatus;
    __asm__ __volatile__ ("csrr %[sstatus], sstatus" : [sstatus] "=r" (sstatus));
    return sstatus;
}

inline void Riscv::w_sstatus(uint64 sstatus) {
    __asm__ __volatile__ ("csrw sstatus, %[sstatus]" : : [sstatus] "r" (sstatus));
}

inline void Riscv::ms_sstatus(uint64 mask) {
    __asm__ __volatile__ ("csrs sstatus, %[mask]" : : [mask] "r" (mask));
}

inline void Riscv::mc_sstatus(uint64 mask) {
    __asm__ __volatile__ ("csrc sstatus, %[mask]" : : [mask] "r" (mask));
}

inline uint64 Riscv::r_sip() {
    uint64 volatile sip;
    __asm__ __volatile__ ("csrr %0, sip" : "=r" (sip));
    return sip;
}

inline void Riscv::w_sip(uint64 sip) {
    __asm__ __volatile__ ("csrw sip, %0" : : "r" (sip));
}

inline void Riscv::ms_sip(uint64 mask) {
    __asm__ __volatile__ ("csrs sip, %[mask]" : : [mask] "r" (mask));
}

inline void Riscv::mc_sip(uint64 mask) {
    __asm__ __volatile__ ("csrc sip, %[mask]" : : [mask] "r" (mask));
}

inline uint64 Riscv::r_sie() {
    uint64 volatile sie;
    __asm__ __volatile__ ("csrr %0, sie" : "=r" (sie));
    return sie;
}

inline void Riscv::w_sie(uint64 sie) {
    __asm__ __volatile__ ("csrw sie, %0" : : "r" (sie));
}

inline void Riscv::ms_sie(uint64 mask) {
    __asm__ __volatile__ ("csrs sie, %0" : : "r" (mask));
}

inline void Riscv::mc_sie(uint64 mask) {
    __asm__ __volatile__ ("csrc sie, %0" : : "r" (mask));
}

inline void Riscv::w_stvec(uint64 stvec) {
    __asm__ __volatile__ ("csrw stvec, %0" : : "r" (stvec));
}

#endif //PROJECT_BASE_RISCV_HPP