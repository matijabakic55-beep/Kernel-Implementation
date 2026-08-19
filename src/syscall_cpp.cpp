#include "../h/syscall_cpp.hpp"

void* operator new(size_t size) {
    return mem_alloc(size);
}

void operator delete(void* p) {
    mem_free(p);
}

Thread::Thread(void (*body)(void*), void* arg)
    : myHandle(nullptr), body(body), arg(arg) {}

Thread::Thread()
    : myHandle(nullptr), body(nullptr), arg(nullptr) {}

Thread::~Thread() {}

void Thread::wrapper(void* arg) {
    if (arg) ((Thread*)arg)->run();
}

int Thread::start() {
    if (myHandle) return -1;
    if (body == nullptr) thread_create(&myHandle, wrapper, this);
    else thread_create(&myHandle, body, arg);
    return 0;
}

void Thread::dispatch() {
    thread_dispatch();
}

int Thread::sleep(time_t t) {
    return time_sleep(t);
}

Semaphore::Semaphore(unsigned init) {
    sem_open(&myHandle, init);
}

Semaphore::~Semaphore() {
    sem_close(myHandle);
}

int Semaphore::wait() {
    return sem_wait(myHandle);
}

int Semaphore::signal() {
    return sem_signal(myHandle);
}

PeriodicThread::PeriodicThread(time_t period)
    : period(period) {}

void PeriodicThread::run() {
    while (period) {
        periodicActivation();
        if (period) time_sleep(period);
    }
}

void PeriodicThread::terminate() {
    period = 0;
}

char Console::getc() {
    return ::getc();
}

void Console::putc(char c) {
    ::putc(c);
}