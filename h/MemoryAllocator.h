#ifndef PROJECT_BASE_V1_1_MEMORYALLOCATOR_H
#define PROJECT_BASE_V1_1_MEMORYALLOCATOR_H
#include "../lib/hw.h"
class MemoryAllocator{
public:
    MemoryAllocator(const MemoryAllocator&) = delete;
    MemoryAllocator& operator=(const MemoryAllocator&) = delete;
    void* allocate(size_t size);
    int free(void* mem);
    static MemoryAllocator* getInstance();

private:
    struct FreeMem{
        FreeMem *next;
        size_t size;
    };
protected:
    FreeMem* remove(FreeMem *chunk);
    void replace (FreeMem *oldM, FreeMem *newM);
    void add (FreeMem *newM);
    void mergeNext(FreeMem *newM);
    void mergePrev(FreeMem *newM);
private:
    MemoryAllocator()=default;
    FreeMem *freeHead;
    static MemoryAllocator instance;
};

#endif
