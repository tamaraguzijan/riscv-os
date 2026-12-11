#include "../lib/hw.h"
#include "../h/syscall_c.hpp"
#include "../h/syscall_cpp.hpp"
#include "../h/PCB.h"

extern void userMain();
extern "C" void trapHandler();

void userMainWrapper(void *arg){
    Semaphore *sem=(Semaphore*)arg;
    userMain();
    sem->signal();
}
void idleFunc(void*) {
    while(1) {thread_dispatch();}
}
void main(){
    asm volatile("csrw stvec, %0"::"r"((uint64)trapHandler));
    PCB mainPCB(nullptr, nullptr, nullptr);
    PCB::running = &mainPCB;

    Thread* idle = new Thread(idleFunc, nullptr);
    idle->start();

    Semaphore *userSem=new Semaphore(0);
    Thread *userThread=new Thread(userMainWrapper, userSem);
    userThread->start();

    asm volatile("csrs sstatus, %0"::"r"(SSTATUS_SIE));
    userSem->wait();

    delete userSem;
    delete idle;
    delete userThread;
}