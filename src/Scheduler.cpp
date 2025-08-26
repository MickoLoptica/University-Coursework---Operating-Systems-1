#include "../h/Scheduler.hpp"

Scheduler::Elem* Scheduler::head = nullptr;
Scheduler::Elem* Scheduler::tail = nullptr;

TCB *Scheduler::get() {
    if (!head) return nullptr;
    Elem* elem = head;
    head = head->next;
    if (!head) tail = nullptr;
    TCB* ret = elem->data;
    MemoryAllocator::getInstance().kfree(elem);
    return ret;
}

void Scheduler::put(TCB* tcb) {
    Elem* elem = (Elem*)MemoryAllocator::getInstance().kmalloc((sizeof(Elem)+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
    elem->data = tcb;
    elem->next = nullptr;
    if (tail) {
        tail->next = elem;
        tail = elem;
    }
    else {
        head = tail = elem;
    }
}

