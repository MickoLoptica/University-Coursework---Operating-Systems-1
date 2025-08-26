#ifndef OS1_VEZBE07_RISCV_CONTEXT_SWITCH_2_INTERRUPT_SCHEDULER_HPP
#define OS1_VEZBE07_RISCV_CONTEXT_SWITCH_2_INTERRUPT_SCHEDULER_HPP

#include "MemoryAllocator.hpp"
#include "TCB.hpp"

class TCB;

class Scheduler {
private:

    struct Elem {
        TCB* data;
        Elem* next;
    };
    static Elem* head;
    static Elem* tail;

public:
    static TCB* get();

    static void put(TCB* tcb);

};

#endif //OS1_VEZBE07_RISCV_CONTEXT_SWITCH_2_INTERRUPT_SCHEDULER_HPP