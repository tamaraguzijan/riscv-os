#include "../h/mySem.h"
#include "../h/MemoryAllocator.h"
void* mySem::operator new(size_t n){
    size_t totalSize=n+16;
    size_t numOfBlocks=totalSize /MEM_BLOCK_SIZE;
    if (totalSize%MEM_BLOCK_SIZE) numOfBlocks++;
    return MemoryAllocator::getInstance()->allocate(numOfBlocks);
}

void mySem::operator delete(void* p){
    MemoryAllocator::getInstance()->free(p);
}
void mySem::block() {
    PCB *pcb=PCB::running;
    pcb->blockPCB();
    if (!head) head=tail=pcb;
    else {
        tail->nextSem=pcb;
        tail=pcb;
    }
    PCB::dispatch();
}
void mySem::unblock() {
    PCB *unblocked=head;
    if (head) head=head->nextSem;
    if (!head) tail= nullptr;
    unblocked->nextSem= nullptr;
    unblocked->unblockPCB();
    if (unblocked) Scheduler::getScheduler()->put(unblocked);
}
int mySem::close() {
    while(head){
        PCB *pcb=head;
        head=head->nextSem;
        pcb->unblockPCB();
        pcb->setRetSem(-1);
        Scheduler::getScheduler()->put(pcb);
    }
    delete this;
    return 0;
}
void mySem::wait() {
    waitN(1);
}

void mySem::signal() {
    PCB *first=head;
    if (first){
        first->waitingN--;
        if (first->waitingN==0) unblock();
    }
    else val++;

}
void mySem::waitN(unsigned n) {
    val-=n;
    if (val<0) {
        PCB::running->waitingN =-val;
        val=0;
        block();
    }
}
void mySem::signalN(unsigned n) {
    for (unsigned i=0; i<n; i++) signal();
}