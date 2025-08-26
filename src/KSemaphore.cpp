#include "../h/KSemaphore.hpp"

int KSemaphore::ksem_open(sem_t* handle, unsigned int init) {
    KSemaphore* semaphore = (KSemaphore*)MemoryAllocator::getInstance().kmalloc((sizeof(KSemaphore) + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE);
    if (semaphore != nullptr) {
        semaphore->val = init;
        semaphore->head = nullptr;
        semaphore->tail = nullptr;
        *handle = semaphore;
        return 0;
    }
    else return -1;
}

int KSemaphore::ksem_close(sem_t handle) {
    if (handle == nullptr) return -1;
    while (handle->head != nullptr) {
        TCB* thread = handle->unblock();
        thread->setBlocked(false);
        Scheduler::put(thread);
    }
    MemoryAllocator::getInstance().kfree(handle);
    return 0;
}

int KSemaphore::ksem_wait(sem_t id) {
    if (id == nullptr) {
        return -1;
    }
    if (id->val > 0) {
        id->val--;
    }
    else {
        TCB::running->setBlocked(true);
        id->block(TCB::running);
        TCB::dispatch();
    }
    return 0;
}

int KSemaphore::ksem_signal(sem_t id) {
    if (id == nullptr) {
        return -1;
    }
    if (id->head == nullptr) {
        id->val++;
    }
    else {
        TCB* thread = id->unblock();
        thread->setBlocked(false);
        Scheduler::put(thread);
    }
    return 0;
}

int KSemaphore::ksem_trywait(sem_t id) {
    if (id == nullptr) {
        return -1;
    }
    if (id->val > 0) {
        return 1;
    }
    else {
        TCB::running->setBlocked(true);
        id->block(TCB::running);
        TCB::dispatch();
        return 0;
    }
}

void KSemaphore::block(TCB *thread) {
    Blocked* elem = (Blocked*)MemoryAllocator::getInstance().kmalloc((sizeof(Blocked)+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
    elem->thread = thread;
    elem->next = nullptr;
    if (this->head == nullptr) {
        this->head = this->tail = elem;
    }
    else {
        this->tail->next = elem;
        this->tail = this->tail->next;
    }
}

TCB* KSemaphore::unblock() {
    if(head == nullptr) return nullptr;
    TCB* ret = head->thread;
    Blocked* old = head;
    head = head->next;
    MemoryAllocator::getInstance().kfree(old);
    return ret;
}