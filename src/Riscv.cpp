#include "../h/Riscv.hpp"

enum OperationCodes {
    MEM_ALLOC = 0x01,
    MEM_FREE = 0x02,
    THREAD_CREATE = 0x11,
    THREAD_EXIT = 0x12,
    THREAD_DISPATCH = 0x13,
    SEM_OPEN = 0x21,
    SEM_CLOSE = 0x22,
    SEM_WAIT = 0x23,
    SEM_SIGNAL = 0x24,
    SEM_TIMEDWAIT = 0x25,
    SEM_TRYWAIT = 0x26,
    TIME_SLEEP = 0x31,
    GETC = 0x41,
    PUTC = 0x42
};

void Riscv::popSppSpie() {
    __asm__ volatile ("csrw sepc, ra");
    __asm__ volatile ("sret");
}

void Riscv::handleSupervisorTrap() {
    uint64 scause = r_scause();
    size_t volatile opCode;
    uint64 volatile arg1;
    uint64 volatile arg2;
    uint64 volatile arg3;
    __asm__ volatile("mv %0, a3" : "=r"(arg3));
    __asm__ volatile("mv %0, a2" : "=r"(arg2));
    __asm__ volatile("mv %0, a1" : "=r"(arg1));
    __asm__ volatile("mv %0, a0": "=r" (opCode));
    if (scause == 0x0000000000000008UL || scause == 0x0000000000000009UL) {
        uint64 volatile sepc = r_sepc() + 4;
        uint64 volatile sstatus = r_sstatus();
        switch (opCode) {
            case MEM_ALLOC: {
                size_t size = (size_t)arg1;
                void* ret = MemoryAllocator::getInstance().kmalloc(size);
                __asm__ volatile("mv a0, %0" : : "r"(ret));
                break;
            }
            case MEM_FREE: {
                void* p = (void*)arg1;
                int ret = MemoryAllocator::getInstance().kfree(p);
                __asm__ volatile("mv a0, %0" : : "r"(ret));
                break;
            }
            case THREAD_CREATE: {
                thread_t* handle = (thread_t*)arg1;
                TCB::Body body = (TCB::Body)arg2;
                void* arg = (void*)arg3;
                void* stack = MemoryAllocator::getInstance().kmalloc((DEFAULT_STACK_SIZE+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
                int ret = TCB::createThread(handle, body, arg, stack);
                __asm__ volatile("mv a0, %0" : :"r"(ret));
                break;
            }
            case THREAD_EXIT: {
                TCB::exitThread();
                int ret = 0;
                __asm__ volatile("mv a0, %0" : :"r"(ret));
                break;
            }
            case THREAD_DISPATCH: {
                TCB::dispatch();
                break;
            }
            case SEM_OPEN: {
                sem_t* handle = (sem_t*)arg1;
                 unsigned init = (unsigned)arg2;
                 int ret = KSemaphore::ksem_open(handle, init);
                 __asm__ volatile("mv a0, %0" : :"r"(ret));
                 break;
            }
            case SEM_CLOSE: {
                sem_t handle = (sem_t)arg1;
                int ret = KSemaphore::ksem_close(handle);
                __asm__ volatile("mv a0, %0" : :"r"(ret));
                break;
            }
            case SEM_WAIT: {
                sem_t id = (sem_t)arg1;
                int ret = KSemaphore::ksem_wait(id);
                __asm__ volatile("mv a0, %0" : :"r"(ret));
                break;
            }
            case SEM_SIGNAL: {
                sem_t id = (sem_t)arg1;
                int ret = KSemaphore::ksem_signal(id);
                __asm__ volatile("mv a0, %0" : :"r"(ret));
                break;
            }
            case SEM_TIMEDWAIT: {
                //
                break;
            }
            case SEM_TRYWAIT: {
                sem_t id = (sem_t)arg1;
                int ret = KSemaphore::ksem_trywait(id);
                __asm__ volatile("mv a0, %0" : :"r"(ret));
                break;
            }
            case TIME_SLEEP: {
                //
                break;
            }
            case GETC: {
                char c;
                c = __getc();
                __asm__ volatile("mv a0, %0" : : "r"(c));
                break;
            }
            case PUTC: {
                char c = (char)arg1;
                __asm__ volatile("mv %0, a1" : "=r"(c));
                __putc(c);
                break;
            }
        }
        w_sepc(sepc);
        w_sstatus(sstatus);
    }
    else if (scause == 0x8000000000000001UL) {
            // interrupt: yes; cause code: supervisor software interrupt (CLINT; machine timer interrupt)
            mc_sip(SIP_SSIP);
    }
    else if (scause == 0x8000000000000009UL) {
        // interrupt: yes; cause code: supervisor external interrupt (PLIC; could be keyboard)
        console_handler();
    }
    else if (scause == 0x0000000000000002UL) {
        //ilegalna instrukcija
    }
    else {
        // unexpected trap cause
    }
}