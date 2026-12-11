#ifndef PROJECT_BASE_V1_1_SCHEDULER_H
#define PROJECT_BASE_V1_1_SCHEDULER_H

#include "PCB.h"

class Scheduler {
public:
    Scheduler(const Scheduler&) = delete;
    Scheduler& operator=(const Scheduler&) = delete;
    void put(PCB *pcb);
    PCB* get();
    static Scheduler* getScheduler();
private:
    Scheduler()=default;
    static Scheduler scheduler;
    PCB *head, *tail;

};


#endif
