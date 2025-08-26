# include "../h/MemoryAllocator.hpp"

MemoryAllocator::FreeMem* MemoryAllocator::freeMemHead = nullptr;
MemoryAllocator* MemoryAllocator::instance = nullptr;
bool MemoryAllocator::initialized = false;

MemoryAllocator& MemoryAllocator::getInstance() {
    static MemoryAllocator instance;
    if (!initialized) {
        size_t startingAddress = (size_t)HEAP_START_ADDR - ((size_t)HEAP_START_ADDR % MEM_BLOCK_SIZE) + MEM_BLOCK_SIZE;
        size_t endingAddress = (size_t)HEAP_END_ADDR;
        freeMemHead = (FreeMem*)((uint64*)startingAddress);
        freeMemHead->next = nullptr;
        freeMemHead->prev = nullptr;
        freeMemHead->size = (endingAddress - startingAddress) / MEM_BLOCK_SIZE;
        initialized = true;
    }
    return instance;
}

void* MemoryAllocator::kmalloc(size_t size) { // size je u BLOKOVIMA
    void* ret= nullptr;
    for(FreeMem* cur=freeMemHead; cur != nullptr; cur=cur->next){
        if(cur->size >= size){
            ret = cur;
            if (cur->size - size == 0) {
                if(cur->prev != nullptr) cur->prev->next = cur->next;
                else freeMemHead = cur->next;
                if (cur->next != nullptr) cur->next->prev = cur->prev;
                cur->size = size;
                break;
            }
            else {
                FreeMem* newfrgm = (FreeMem*)((uint64*)cur + size * MEM_BLOCK_SIZE);
                if (cur->prev) cur->prev->next = newfrgm;
                else freeMemHead = newfrgm;
                if (cur->next) cur->next->prev = newfrgm;
                newfrgm->prev = cur->prev;
                newfrgm->next = cur->next;
                newfrgm->size = cur->size - size;
                cur->size = size;
                break;
            }
        }
    }
    return (uint64*)ret + sizeof(FreeMem);
}

int MemoryAllocator::kfree(void* data) {
    if ((uint64*)data>(uint64*)HEAP_END_ADDR || (uint64*)data<(uint64*)HEAP_START_ADDR) return -1;
    FreeMem* cur = 0;
    if (freeMemHead==nullptr || (char*)data<(char*)freeMemHead) cur = 0;
    else{
        for(cur=freeMemHead; cur->next!=0 && (char*)data>(char*)(cur->next); cur=cur->next);
    }
    FreeMem* newSeg = (FreeMem*)((uint64*)data - sizeof(FreeMem));
    newSeg->prev = cur;
    if (cur) newSeg->next = cur->next;
    else newSeg->next = freeMemHead;
    if (newSeg->next) newSeg->next->prev = newSeg;
    if (cur) cur->next = newSeg;
    else freeMemHead = newSeg;
    tryToJoin(newSeg);
    tryToJoin(cur);
    return 0;
}

int MemoryAllocator::tryToJoin(FreeMem *cur) {
    if (!cur) return -1;
    if (cur->next && (char*)cur+cur->size*MEM_BLOCK_SIZE == (char*)(cur->next)) {
        cur->size += cur->next->size;
        cur->next = cur->next->next;
        if (cur->next) cur->next->prev = cur;
        return 0;
    }
    else return -1;
}