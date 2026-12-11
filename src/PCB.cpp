#include"../h/PCB.h"
#include "../h/MemoryAllocator.h"
#include "../h/syscall_c.hpp"
#include "../h/initKernel.h"
#include "../h/Scheduler.h"

PCB* PCB::running = nullptr;
uint64 PCB::timeSliceCounter=0;
PCB* PCB::sleepHead= nullptr;

void* PCB::operator new(size_t n){
    size_t totalSize=n+16;
    size_t numOfBlocks=totalSize /MEM_BLOCK_SIZE;
    if (totalSize%MEM_BLOCK_SIZE) numOfBlocks++;
    return MemoryAllocator::getInstance()->allocate(numOfBlocks);
}

void PCB::operator delete(void* p){
    MemoryAllocator::getInstance()->free(p);
}
void PCB::threadWrapper() {
    startThread();
    PCB::running->start_routine(PCB::running->arg);
    thread_exit();
}
void PCB::startThread() {
    asm volatile("csrw sepc, ra");
    asm volatile("sret");
}
void PCB::dispatch() {
    PCB *oldRunning=running;
    if (!oldRunning->isFinished()&&!oldRunning->isBlocked()) Scheduler::getScheduler()->put(oldRunning);
    running=Scheduler::getScheduler()->get();
    if (running->isSMode){
        asm volatile ("csrs sstatus, %0"::"r"(SSTATUS_SPP));
    }
    else {
        asm volatile ("csrc sstatus, %0"::"r"(SSTATUS_SPP));
    }
    PCB::contextSwitch(&oldRunning->context, &running->context);
    if (oldRunning->isFinished()) delete oldRunning;
}
void PCB::addSleeping(unsigned time) {
    PCB *oldRunning=running;
    oldRunning->blockPCB();
    oldRunning->relTime=time;
    oldRunning->nextSleep = nullptr;
    if (!sleepHead) sleepHead=oldRunning;
    else {
        PCB *tmp = sleepHead, *prev = nullptr;
        while (tmp && oldRunning->relTime > tmp->relTime) {
            oldRunning->relTime -= tmp->relTime;
            prev = tmp;
            tmp = tmp->nextSleep;
        }

        if (tmp) tmp->relTime -= oldRunning->relTime;
        oldRunning->nextSleep = tmp;
        if (prev) prev->nextSleep = oldRunning;
        else sleepHead = oldRunning;

    }
}
void PCB::onePeriodTimeTick(){
    if (!sleepHead) {
        return;
    }
    sleepHead->relTime--;
    while (sleepHead && sleepHead->relTime==0){
        PCB *tmp=sleepHead;
        sleepHead=sleepHead->nextSleep;
        tmp->nextSleep= nullptr;
        tmp->unblockPCB();
        Scheduler::getScheduler()->put(tmp);
    }
}
