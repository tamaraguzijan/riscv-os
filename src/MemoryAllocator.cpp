#include "../h/MemoryAllocator.h"

MemoryAllocator MemoryAllocator::instance;

MemoryAllocator::FreeMem* MemoryAllocator::remove(FreeMem *chunk) {
    FreeMem *tmp=freeHead, *prev= nullptr;
    while (tmp&&tmp!=chunk){
        prev=tmp;
        tmp=tmp->next;
    }
    if (prev) prev->next=tmp->next;
    else freeHead=tmp->next;
    tmp->next= nullptr;
    return tmp;

}
void MemoryAllocator::replace(FreeMem *oldM, FreeMem *newM) {
    FreeMem *tmp=freeHead, *prev= nullptr;
    newM->next= nullptr;
    while (tmp&&tmp!=oldM){
        prev=tmp;
        tmp=tmp->next;
    }
    if (prev) prev->next=newM;
    else freeHead=newM;
    newM->next=tmp->next;
    tmp->next= nullptr;
}
void MemoryAllocator::add(FreeMem *newM) {
    FreeMem *tmp=freeHead, *prev= nullptr;
    while (tmp){
        if ((char*)newM<(char*)tmp) break;
        prev=tmp;
        tmp=tmp->next;

    }
    if (prev) prev->next=newM;
    else freeHead=newM;
    newM->next=tmp;
}
void MemoryAllocator::mergeNext(FreeMem *newM) {
    if (!newM->next) return;
    if ((char*)newM+newM->size==(char*)newM->next){
        newM->size+=newM->next->size;
        remove(newM->next);
    }
}
void MemoryAllocator::mergePrev(FreeMem *newM) {
    if (newM==freeHead) return;
    FreeMem *tmp=freeHead, *prev= nullptr;
    while (tmp&&tmp!=newM){
        prev=tmp;
        tmp=tmp->next;
    }
    if ((char *)prev+prev->size==(char *)newM){
        prev->size+=newM->size;
        remove(newM);
    }
}
void* MemoryAllocator::allocate(size_t size) {
    size=size*MEM_BLOCK_SIZE;

    for (FreeMem *tmp=freeHead; tmp; tmp=tmp->next){
        if (tmp->size==size){
            FreeMem *alloc=remove(tmp);
            alloc->size=size;
            return (char*)alloc+sizeof(FreeMem);
        }
        if (tmp->size>size) {
            FreeMem *alloc=tmp;
            FreeMem *replacement=(FreeMem*)((char*)tmp + size);
            replacement->size=tmp->size-size;
            replace(tmp, replacement);
            alloc->size=size;
            return (char*)alloc+sizeof(FreeMem);
        }
    }
    return nullptr;
}

int MemoryAllocator::free(void *mem) {
    if (mem== nullptr) return -1;
    if ((char*)mem>(char*)HEAP_END_ADDR-1) return -1;
    if ((char*)mem<(char*)HEAP_START_ADDR) return -1;
    FreeMem *newF=(FreeMem*)((char*)mem-sizeof(FreeMem));
    add(newF);
    mergeNext(newF);
    mergePrev(newF);
    return 0;
}

MemoryAllocator* MemoryAllocator::getInstance() {
    static bool initialized=false;
    if (!initialized){
        instance.freeHead=(FreeMem*)HEAP_START_ADDR;
        instance.freeHead->next= nullptr;
        instance.freeHead->size=(size_t)HEAP_END_ADDR-(size_t)(HEAP_START_ADDR);
        initialized=true;
    }
    return &instance;
}
