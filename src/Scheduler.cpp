#include "../h/Scheduler.h"

Scheduler Scheduler::scheduler;
Scheduler * Scheduler::getScheduler() {
    static bool schedulerInitialized=false;
    if (!schedulerInitialized){
        scheduler.head= nullptr;
        scheduler.tail= nullptr;
        schedulerInitialized = true;
    }
    return &scheduler;
}
void Scheduler::put(PCB *pcb){
    pcb->next= nullptr;
    if (!head) head=tail=pcb;
    else {
        tail->next=pcb;
        tail=pcb;
    }

}
PCB* Scheduler::get() {
    if (!head) return nullptr;
    PCB *ret=head;
    head=head->next;
    if (!head) tail= nullptr;
    ret->next= nullptr;
    return ret;

}

