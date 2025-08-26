#include "../h/TCB.hpp"

TCB* TCB::running = nullptr;

int TCB::createThread(thread_t* handle, Body body, void* arg, void* stack_space) {
    TCB* thread = (TCB*)MemoryAllocator::getInstance().kmalloc((sizeof(TCB)+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
    if (body != nullptr) {
        thread->body = body;
        thread->arg = arg;
        thread->finished = false;
        thread->blocked = false;
        thread->system = false;
        thread->stack = (char*)stack_space;
        thread->context.ra = (uint64) &threadWrapper;
        thread->context.sp = (uint64) &(thread->stack)[DEFAULT_STACK_SIZE];
        Scheduler::put(thread);
    }
    else {
        thread->system = true;
    }
    *handle = thread;
    if (thread) return 0;
    else return -1;
}

int TCB::exitThread() {
    if (TCB::running == nullptr ) return -1;
    TCB::running->setFinished(true);
    dispatch();
    return 0;
}

void TCB::yield() {
    uint64 op = 0x13;
    __asm__ volatile("mv a0, %0" : : "r"(op));
    __asm__ volatile ("ecall");
}

void TCB::dispatch() {
    TCB* old = running;
    if (!(old->isFinished()) && !(old->isBlocked())) {
        Scheduler::put(old);
    }
    running = Scheduler::get();
    TCB::contextSwitch(&old->context, &running->context);
}

void TCB::threadWrapper() {
    if (TCB::running->system==true) {
        Riscv::ms_sstatus(Riscv::BitMaskSstatus::SSTATUS_SPP);
    }
    else {
        Riscv::mc_sstatus(Riscv::BitMaskSstatus::SSTATUS_SPP);
    }
    Riscv::popSppSpie();
    running->body(running->arg);
    running->setFinished(true);
    TCB::yield();
}

void* TCB::operator new(size_t size) {
    return MemoryAllocator::getInstance().kmalloc((size+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
}

void* TCB::operator new[](size_t size) {
    return MemoryAllocator::getInstance().kmalloc((size+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
}

void TCB::operator delete(void* p) noexcept {
    MemoryAllocator::getInstance().kfree(p);
}

void TCB::operator delete[](void* p) noexcept {
    MemoryAllocator::getInstance().kfree(p);
}