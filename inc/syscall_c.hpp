#ifndef PROJECT_BASE_SYSCALL_C_HPP
#define PROJECT_BASE_SYSCALL_C_HPP

#include "../lib/hw.h"
class TCB;
typedef TCB* thread_t;
class Sem;
typedef Sem* sem_t;
constexpr int EOF = -1;

void* mem_alloc(size_t size);
int mem_free(void* p);
void thread_dispatch();
int thread_exit();
int thread_create(thread_t* handle, void(*start_routine)(void*), void* argument);
int sem_open(sem_t* sem, unsigned init);
int sem_close(sem_t handle);
int sem_wait(sem_t id);
int sem_signal(sem_t id);
int sem_wait_n(sem_t id, unsigned n);
int sem_signal_n(sem_t id, unsigned n);
int time_sleep(time_t time);
char getc();
void putc(char c);

uint64 syscall();

#endif //PROJECT_BASE_SYSCALL_C_HPP