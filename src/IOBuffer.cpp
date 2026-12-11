#include "../h/IOBuffer.h"
void IOBuffer::putIntoBuffer(char c) {
    buffer[tail]=c;
    tail=(tail+1)%size;
    count++;
}
char IOBuffer::takeFromBuffer() {
    char c=buffer[head];
    head=(head+1)%size;
    count--;
    return c;
}
void* IOBuffer::operator new(size_t n){
    size_t totalSize = n + 16;
    size_t numOfBlocks = totalSize / MEM_BLOCK_SIZE;
    if (totalSize % MEM_BLOCK_SIZE) numOfBlocks++;
    return MemoryAllocator::getInstance()->allocate(numOfBlocks);
}

void IOBuffer::operator delete(void* p){
    MemoryAllocator::getInstance()->free(p);
}