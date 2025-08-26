#ifndef OS1_VEZBE07_RISCV_CONTEXT_SWITCH_2_INTERRUPT_TCB_HPP
#define OS1_VEZBE07_RISCV_CONTEXT_SWITCH_2_INTERRUPT_TCB_HPP

#include "MemoryAllocator.hpp"
#include "Riscv.hpp"
#include "Scheduler.hpp"
#include "syscall_c.hpp"

// Thread Control Block
class TCB
{
public:

    ~TCB() { delete[] stack; }

    bool isFinished() const { return finished; }

    void setFinished(bool value) { finished = value; }

    bool isBlocked() const { return blocked; }

    void setBlocked(bool value) { blocked = value; }

    bool isSystem() const { return system; }

    void setSystem(bool value) { system = value; }

    using Body = void (*)(void*);

    static int createThread(thread_t * handle, Body body, void* arg, void* stack_space);

    static int exitThread();

    void startThread();

    static void yield();

    static void dispatch();

    static TCB* running;

    void* operator new(size_t size);
    void* operator new[](size_t size);
    void operator delete(void* p) noexcept;
    void operator delete[](void* p) noexcept;

    friend class Riscv;
    friend class Semaphore;

private:

    struct Context {
        uint64 ra;
        uint64 sp;
    };

    Body body;
    void* arg;
    char* stack;
    Context context;
    bool finished;
    bool blocked;
    bool system;

    static void threadWrapper();

    static void contextSwitch(Context *oldContext, Context *runningContext);

};

#endif //OS1_VEZBE07_RISCV_CONTEXT_SWITCH_2_INTERRUPT_TCB_HPP