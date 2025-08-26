#include "../h/MemoryAllocator.hpp"
#include "../h/Riscv.hpp"
#include "../h/syscall_c.hpp"
#include "../h/TCB.hpp"

extern void userMain();

void wrapperUserMain(void*) {
    userMain();
}

void main(){

    TCB* mainThread;
    TCB* userMainThread;

    TCB::createThread(&mainThread, nullptr, nullptr, nullptr);
    TCB::running = mainThread;

    void* userStack = MemoryAllocator::getInstance().kmalloc((DEFAULT_STACK_SIZE+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
    TCB::createThread(&userMainThread, &wrapperUserMain, nullptr, userStack);

    Riscv::w_stvec((uint64) &Riscv::supervisorTrap);
    Riscv::ms_sstatus(Riscv::SSTATUS_SIE); //dozvoljavaju se spoljasnji prekidi

    while (!(userMainThread->isFinished())) {
        thread_dispatch();
    }

    delete userMainThread;
    delete mainThread;

}