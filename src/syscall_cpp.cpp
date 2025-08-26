#include "../h/syscall_cpp.hpp"
#include "../h/TCB.hpp"

void* operator new (size_t size) {
    return mem_alloc(size);
}


void operator delete(void* p) {
    mem_free(p);
}

void* operator new[](size_t size) {
    return mem_alloc(size);
}


void operator delete[](void* p) {
    mem_free(p);
}

Thread::Thread(void (*body)(void *), void *arg) {
    myHandle = nullptr;
    this->body = body;
    this->arg = arg;
}

Thread::~Thread() noexcept {
    delete myHandle;
}

int Thread::start() {
    if(myHandle == nullptr) {
        thread_create(&myHandle, body, arg);
        return 0;
    }
    else return -1;
}

void Thread::dispatch() {
    thread_dispatch();
}

int Thread::sleep(time_t) {
    return 0;
}

Thread::Thread() {
    thread_create(&myHandle, runWrapper, this);
}

void Thread::runWrapper(void *t) {
    Thread* thread = (Thread*)t;
    thread->run();
}

Semaphore::Semaphore(unsigned int init) {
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

int Semaphore::timedWait(time_t) {
    return 0;
}

int Semaphore::tryWait() {
    return sem_trywait(myHandle);
}

char Console::getc() {
    return ::getc();
}

void Console::putc(char c) {
    ::putc(c);
}
