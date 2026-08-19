#include "../lib/hw.h"
#include "../h/syscall_c.hpp"

uint64 syscall() {
    // pc <= stvec; sepc <= pc, switch to privileged mode, change sstatus
    __asm__ volatile ("ecall \n" );
    uint64 volatile ret;
    __asm__ volatile ("mv %0, a0" : "=r"(ret)); // ret <= a0; read return value from a0
    return ret;
}

// C API :

void* mem_alloc(size_t size) {
    uint64 blocks = (uint64)((size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE);
    __asm__ volatile("mv a1, %0" : : "r"(blocks));
    __asm__ volatile("li a0, 0x01");
    return (void*)syscall();
}

int mem_free(void* p) {
    __asm__ volatile("mv a1, %0" : : "r"((uint64)p));
    __asm__ volatile("li a0, 0x02");
    return (int)syscall();
}

void thread_dispatch() {
    __asm__ volatile("li a0, 0x13");
    return (void)syscall();
}

int thread_exit() {
    __asm__ volatile("li a0, 0x12");
    return (int)syscall();
}

int thread_create(thread_t* handle, void(*start_routine)(void*), void* argument) {
    void *stack = nullptr;
    if (start_routine != nullptr) stack = mem_alloc(DEFAULT_STACK_SIZE);
    __asm__ volatile("mv a4, %0" : : "r"(stack));
    __asm__ volatile("mv a3, %0" : : "r"(argument));
    __asm__ volatile("mv a2, %0" : : "r"(start_routine));
    __asm__ volatile("mv a1, %0" : : "r"(handle));
    __asm__ volatile("li a0, 0x11");
    return (int)syscall();
}

int sem_open(sem_t *sem, unsigned init) {
    __asm__ volatile("mv a2, %0" : : "r"(init));
    __asm__ volatile("mv a1, %0" : : "r"(sem));
    __asm__ volatile("li a0, 0x21");
    return (int)syscall();
}

int sem_close(sem_t sem) {
    __asm__ volatile("mv a1, %0" : : "r"(sem));
    __asm__ volatile("li a0, 0x22");
    return (int)syscall();
}

int sem_wait(sem_t id) {
    __asm__ volatile("mv a1, %0" : : "r"(id));
    __asm__ volatile("li a0, 0x23");
    return (int)syscall();
}

int sem_signal(sem_t id) {
    __asm__ volatile("mv a1, %0" : : "r"(id));
    __asm__ volatile("li a0, 0x24");
    return (int)syscall();
}

int sem_wait_n(sem_t id, unsigned n) {
    __asm__ volatile("mv a2, %0" : : "r"(n));
    __asm__ volatile("mv a1, %0" : : "r"(id));
    __asm__ volatile("li a0, 0x25");
    return (int)syscall();
}

int sem_signal_n(sem_t id, unsigned n) {
    __asm__ volatile("mv a2, %0" : : "r"(n));
    __asm__ volatile("mv a1, %0" : : "r"(id));
    __asm__ volatile("li a0, 0x26");
    return (int)syscall();
}

int time_sleep(time_t time) {
    __asm__ volatile("mv a1, %0" : : "r"(time));
    __asm__ volatile("li a0, 0x31");
    return (int)syscall();
}

char getc() {
    __asm__ volatile("li a0, 0x41");
    return (char)syscall();
}

void putc(char c) {
    __asm__ volatile("mv a1, %0" : : "r"(c));
    __asm__ volatile("li a0, 0x42");
    return (void)syscall();
}