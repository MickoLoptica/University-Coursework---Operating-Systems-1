#ifndef _MemoryAllocator_hpp_
#define _MemoryAllocator_hpp_

#include "../lib/hw.h"

class MemoryAllocator {
public:

    static MemoryAllocator& getInstance();

    void* kmalloc(size_t size); //size je u BLOKOVIMA
    int kfree(void* data);

private:

    struct FreeMem {
        FreeMem* next;
        FreeMem* prev;
        size_t size; //size je u BLOKOVIMA
    };
    static FreeMem* freeMemHead;
    static MemoryAllocator* instance;
    static bool initialized;

    MemoryAllocator() = default;
    ~MemoryAllocator() = default;

    MemoryAllocator(const MemoryAllocator&) = delete;
    MemoryAllocator operator = (const MemoryAllocator&) = delete;

    int tryToJoin(FreeMem* cur);

};

#endif // !_MemoryAllocator_hpp_