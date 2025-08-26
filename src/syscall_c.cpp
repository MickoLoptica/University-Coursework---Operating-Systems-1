#include "../h/syscall_c.hpp"

void* mem_alloc(size_t size){
    uint64 op = 0x01;
    size_t sizeInBlocks = (size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;
    __asm__ volatile("mv a1, %0" : :"r" (sizeInBlocks));
    __asm__ volatile("mv a0, %0" : :"r" (op));
    __asm__ volatile("ecall");
    void* p = nullptr;
    __asm__ volatile("mv %0, a0": "=r"(p));
    return p;
}

int mem_free(void *p){
    uint64 op = 0x02;
    __asm__ volatile("mv a1, %0" : : "r"(p));
    __asm__ volatile("mv a0, %0" : : "r"(op));
    __asm__ volatile("ecall");
    size_t ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));
    return ret;
}

int thread_create(thread_t* handle, void(*start_routine)(void*), void* arg) {
    uint64 op = 0x11;
    __asm__ volatile("mv a3, %0" : : "r"(arg));
    __asm__ volatile("mv a2, %0" : : "r"(start_routine));
    __asm__ volatile("mv a1, %0" : : "r"(handle));
    __asm__ volatile("mv a0, %0" : : "r"(op));
    __asm__ volatile("ecall");
    uint64 ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));
    return ret;
}

int thread_exit() {
    uint64 op = 0x12;
    __asm__ volatile("mv a0, %0" : : "r"(op));
    __asm__ volatile("ecall");
    uint64 ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));
    return ret;
}

void thread_dispatch() {
    uint64 op = 0x13;
    __asm__ volatile("mv a0, %0" : : "r"(op));
    __asm__ volatile("ecall");
}

int sem_open(sem_t* handle, unsigned init) {
    uint64 op = 0x21;
    __asm__ volatile("mv a2, %0" : : "r"(init));
    __asm__ volatile("mv a1, %0" : : "r"(handle));
    __asm__ volatile("mv a0, %0" : : "r"(op));
    __asm__ volatile("ecall");
    uint64 ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));
    return ret;
}

int sem_close(sem_t handle) {
    uint64 op = 0x22;
    __asm__ volatile("mv a1, %0" : : "r"(handle));
    __asm__ volatile("mv a0, %0" : : "r"(op));
    __asm__ volatile("ecall");
    uint64 ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));
    return ret;
}

int sem_wait(sem_t id) {
    uint64 op = 0x23;
    __asm__ volatile("mv a1, %0" : : "r"(id));
    __asm__ volatile("mv a0, %0" : : "r"(op));
    __asm__ volatile("ecall");
    uint64 ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));
    return ret;
}

int sem_signal(sem_t id) {
    uint64 op = 0x24;
    __asm__ volatile("mv a1, %0" : : "r"(id));
    __asm__ volatile("mv a0, %0" : : "r"(op));
    __asm__ volatile("ecall");
    uint64 ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));
    return ret;
}

int sem_trywait(sem_t id) {
    uint64 op = 0x26;
    __asm__ volatile("mv a1, %0" : : "r"(id));
    __asm__ volatile("mv a0, %0" : : "r"(op));
    __asm__ volatile("ecall");
    uint64 ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));
    return ret;
}

int time_sleep(time_t) {
    return 0;
}

char getc() {
    uint64 op = 0x41;
    __asm__ volatile("mv a0, %0" : : "r"(op));
    __asm__ volatile("ecall");
    char ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));
    return ret;
}

void putc(char c) {
    uint64 op = 0x42;
    __asm__ volatile("mv a1, %0" : : "r"(c));
    __asm__ volatile("mv a0, %0" : : "r"(op));
    __asm__ volatile("ecall");
}