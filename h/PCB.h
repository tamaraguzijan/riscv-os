#ifndef PROJECT_BASE_V1_1_PCB_H
#define PROJECT_BASE_V1_1_PCB_H
#include "../lib/hw.h"
#include "../lib/console.h"
#include "initKernel.h"
class Scheduler;
class mySem;
typedef void (*Body)(void*);

class PCB {
public:
    PCB(Body body, void*argument, void* stackPointer):
    waitingN(0),
    timeSlice(DEFAULT_TIME_SLICE),
    relTime(0),
    nextSleep(nullptr),
    stack((uint64*)stackPointer),
    start_routine(body),
    arg(argument),
    next(nullptr),
    nextSem(nullptr),
    context({(uint64)&threadWrapper, (uint64) stack }),
    finished(false),
    blocked(false),
    retSem(0)
    {
        if (body == nullptr) {
            context.ra = 0;
            context.sp = 0;
            isSMode=true;
        } else {
            context.ra = (uint64)&threadWrapper;
            context.sp = (uint64)stack;
            isSMode=false;
        }
    }
    static void dispatch();
    static void threadWrapper();
    void* operator new(size_t n);
    void operator delete(void* p);
    friend class Scheduler;
    friend class mySem;
    static PCB *running;
    static uint64 timeSliceCounter;
    static void startThread();
    static void addSleeping(unsigned time);
    static void onePeriodTimeTick();
    bool isFinished() const {return finished;}
    void setFinished()  {finished=true;}
    bool isBlocked() const {return blocked;}
    void blockPCB(){blocked=true;}
    void unblockPCB(){blocked=false;}
    int getRetSem() const {return retSem;}
    void setRetSem(int r){retSem=r;}
    int waitingN;
    uint64 timeSlice;
    uint64 relTime;
    PCB* nextSleep;
    static PCB *sleepHead;
    bool isSMode;
private:
    struct Context{
        uint64 ra;
        uint64 sp;
    };
    uint64* stack;
    Body start_routine;
    void* arg;
    PCB *next;
    PCB *nextSem;
    Context context;
    bool finished;
    bool blocked;
    int retSem;
    static void contextSwitch(Context *oldContext, Context *newContext);
};



#endif
