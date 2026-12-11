#include "../h/syscall_c.hpp"
#include "../h/MemoryAllocator.h"

void* mem_alloc(size_t size){
    void *ptr;
    size_t totalSize=size+16;
    size_t numOfBlocks=totalSize /MEM_BLOCK_SIZE;
    if (totalSize%MEM_BLOCK_SIZE) numOfBlocks++;
    asm volatile (
            "li a0, 0x01\n"
            "mv a1, %1\n"
            "ecall\n"
            "mv %0, a0\n"
            :"=r"(ptr)
            :"r"(numOfBlocks)
            :"a0","a1");

    return ptr;
}

int mem_free(void* ptr){
    int ret=0;
    asm volatile (
            "li a0, 0x02\n"
            "mv a1, %1\n"
            "ecall\n"
            "mv %0, a0\n"
            :"=r"(ret)
            :"r"(ptr)
            :"a0", "a1");
    return ret;
}
int thread_create (thread_t* handle, void(*start_routine)(void*), void* arg){
    int ret;
    void *stack= mem_alloc(DEFAULT_STACK_SIZE);
    if (!stack) return -1;
    void* sp = (char*)stack + DEFAULT_STACK_SIZE;
    asm volatile (
            "li a0, 0x11\n"
            "mv a1, %1\n"
            "mv a2, %2\n"
            "mv a3, %3\n"
            "mv a4, %4\n"
            "ecall\n"
            "mv %0, a0\n"
            :"=r" (ret)
            :"r"((uint64)handle), "r"((uint64)start_routine), "r"(arg),"r"(sp)
            :"a0", "a1", "a2", "a3", "a4");
    if (ret != 0) mem_free(stack);
    return ret;
}
void thread_dispatch(){
    asm volatile("li a0, 0x13\n"
                "ecall");
}
int thread_exit(){
    asm volatile ("li a0, 0x12\n"
                  "ecall");
    return 0;
}
int sem_open(sem_t* handle, unsigned init){
    int ret;
    asm volatile (
    "li a0, 0x21\n"
    "mv a1, %1\n"
    "mv a2, %2\n"
    "ecall\n"
    "mv %0, a0\n"
    :"=r" (ret)
    :"r"((uint64)handle), "r"((uint64)init)
    :"a0", "a1", "a2");
    return ret;
}
int sem_close(sem_t handle){
    int ret;
    asm volatile (
    "li a0, 0x22\n"
    "mv a1, %1\n"
    "ecall\n"
    "mv %0, a0\n"
    :"=r" (ret)
    :"r"((uint64)handle)
    :"a0", "a1");
    return ret;

}
int sem_wait (sem_t id){

    int ret;
    asm volatile (
    "li a0, 0x23\n"
    "mv a1, %1\n"
    "ecall\n"
    "mv %0, a0\n"
    :"=r" (ret)
    :"r"((uint64)id)
    :"a0", "a1");
    return ret;
}
int sem_signal (sem_t id){
    int ret;
    asm volatile (
    "li a0, 0x24\n"
    "mv a1, %1\n"
    "ecall\n"
    "mv %0, a0\n"
    :"=r" (ret)
    :"r"((uint64)id)
    :"a0", "a1");
    return ret;
}
int sem_wait_n(sem_t id, unsigned n) {
    int ret;
    asm volatile (
    "li a0, 0x25\n"
    "mv a1, %1\n"
    "mv a2, %2\n"
    "ecall\n"
    "mv %0, a0\n"
    :"=r" (ret)
    :"r"((uint64)id), "r"((uint64)n)
    :"a0", "a1", "a2");
    return ret;
}
int sem_signal_n(sem_t id, unsigned n) {
    int ret;
    asm volatile (
    "li a0, 0x26\n"
    "mv a1, %1\n"
    "mv a2, %2\n"
    "ecall\n"
    "mv %0, a0\n"
    :"=r" (ret)
    :"r"((uint64)id), "r"((uint64)n)
    :"a0", "a1", "a2");
    return ret;
}
int time_sleep(time_t time){
    int ret;
    asm volatile (
    "li a0, 0x31\n"
    "mv a1, %1\n"
    "ecall\n"
    "mv %0, a0\n"
    :"=r" (ret)
    :"r"((uint64)time)
    :"a0", "a1");
    return ret;
}
char getc(){
    char ch;
    asm volatile (
    "li a0, 0x41\n"
    "ecall\n"
    "mv %0, a0\n"
    :"=r" (ch)
    :
    :"a0", "a1");
    return ch;
}
void putc(char c){
    asm volatile (
    "mv a1, %0\n"
    "li a0, 0x42\n"
    "ecall"
    : :"r"((uint64)c)
    :"a0", "a1");
}