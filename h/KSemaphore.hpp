#ifndef _KSemaphore_hpp_
#define _KSemaphore_hpp_

#include "MemoryAllocator.hpp"
#include "syscall_c.hpp"
#include "TCB.hpp"

class KSemaphore {
public:

    KSemaphore(unsigned short init = 1) : val(init) {
        val = init;
    }

    static int ksem_open(sem_t* handle, unsigned init);

    static int ksem_close(sem_t handle);

    static int ksem_wait(sem_t id);

    static int ksem_signal(sem_t id);

    static int ksem_trywait(sem_t id);

    int value() const { return val; }

private:

    int val;

    struct Blocked {
        TCB* thread;
        Blocked* next;
    };
    Blocked* head;
    Blocked* tail;

    TCB* unblock();

    void block(TCB *tcb);

};

#endif // !_KSemaphore_hpp_