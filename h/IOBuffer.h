#ifndef OSSTARI_IOBUFFER_H
#define OSSTARI_IOBUFFER_H
#include "MemoryAllocator.h"
class IOBuffer{
public:
    static const int BUFFER_SIZE = 256;
    IOBuffer(): head(0), tail(0), count(0), size(BUFFER_SIZE){}
    bool isFull() const { return count==size; }
    bool isEmpty() const { return count==0;}
    void putIntoBuffer(char c);
    char takeFromBuffer();
    void* operator new(size_t n);
    void operator delete(void* ptr);
private:
    int head, tail, count, size;
    char buffer[BUFFER_SIZE];

};
#endif
