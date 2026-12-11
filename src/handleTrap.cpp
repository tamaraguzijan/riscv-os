#include "../h/syscall_c.hpp"
#include "../h/MemoryAllocator.h"
#include "../h/PCB.h"
#include "../h/mySem.h"
#include "../h/Scheduler.h"
#include "../h/myConsole.h"

extern "C" void handleTrap(uint64* regs){
    uint64 volatile scause, sepc, sstatus;
    asm volatile("csrr %0, scause":"=r"(scause));
    asm volatile("csrr %0, sepc":"=r"(sepc));
    asm volatile("csrr %0, sstatus":"=r"(sstatus));
    if (scause==0x08||scause==0x09){
        sepc+=4;
        uint64 cause=regs[10];
        switch(cause){
            case 0x01:{

                size_t size=regs[11];
                MemoryAllocator *instance=MemoryAllocator::getInstance();
                void* ptrRet=instance->allocate(size);
                regs[10]=(uint64)ptrRet;

                break;
            }
            case 0x02:{
                void* ptr=(void*)regs[11];
                MemoryAllocator *instance=MemoryAllocator::getInstance();
                int ret=instance->free(ptr);
                regs[10]=(uint64)ret;
                break;
            }

            case 0x11:{
                thread_t* handle=(thread_t *)regs[11];
                if (handle== nullptr){
                    regs[10]=-1;
                    break;
                }
                void (*start_routine)(void*)=(void(*)(void*))regs[12];
                void* arg=(void*)regs[13];
                void *sp=(void*)regs[14];
                PCB *pcb=new PCB(start_routine,arg,sp);
                Scheduler::getScheduler()->put(pcb);
                *handle=pcb;
                int ret=0;
                regs[10]=(uint64)ret;
                break;
            }

            case 0x12:{
                PCB::running->setFinished();
                PCB::dispatch();
                break;
            }
            case 0x13:{
                PCB::dispatch();
                break;
            }
            case 0x21:{
                sem_t* handle=(sem_t*)regs[11];
                if (handle== nullptr){
                    regs[10]=-1;
                    break;
                }
                unsigned init=(unsigned ) regs[12];
                mySem *sem=new mySem(init);
                *handle=sem;
                int ret=0;
                regs[10]=(uint64)ret;
                break;
            }
            case 0x22:{
                mySem *sem=(mySem*)regs[11];
                if (sem== nullptr) {
                    regs[10]=-1;
                    break;
                }
                int ret=sem->close();
                regs[10]=(uint64)ret;
                break;

            }
            case 0x23:{
                mySem *sem=(mySem*)regs[11];
                if (sem== nullptr) {
                    regs[10]=-1;
                    break;
                }
                sem->wait();
                regs[10]=(uint64)PCB::running->getRetSem();
                PCB::running->setRetSem(0);
                break;
            }
            case 0x24:{
                int ret=0;
                mySem *sem=(mySem*)regs[11];
                if (sem== nullptr) {
                    regs[10]=-1;
                    break;
                }
                sem->signal();
                regs[10]=(uint64)ret;
                break;
            }
            case 0x25:{
                mySem *sem=(mySem*) regs[11];
                if (sem== nullptr) {
                    regs[10]=-1;
                    break;
                }
                unsigned n = (unsigned) regs[12];
                sem->waitN(n);
                regs[10]=(uint64)PCB::running->getRetSem();
                PCB::running->setRetSem(0);
                break;
            }
            case 0x26:{
                int ret=0;
                mySem *sem=(mySem*) regs[11];
                if (sem== nullptr) {
                    regs[10]=-1;
                    break;
                }
                unsigned n=(unsigned )regs[12];
                sem->signalN(n);
                regs[10]=(uint64)ret;
                break;
            }
            case 0x31:{
                int ret=0;
                uint64 time=regs[11];
                if (time==0) {
                    regs[10]=-1;
                    break;
                }
                PCB::addSleeping(time);
                PCB::dispatch();
                regs[10]=ret;
                break;
            }

            case 0x41:{
                char c=myConsole::getConsole()->get();
                regs[10]=c;
                break;
            }

            case 0x42:{
                char c=regs[11];
                myConsole::getConsole()->put(c);
                break;
            }
            default:
                break;
        }
        asm volatile("csrw sepc, %0":: "r"(sepc));
        asm volatile ("csrw sstatus, %0"::"r"(sstatus));
    }
    else if (scause==0x8000000000000001UL){
        asm volatile("csrc sip, %0"::"r"(SIP_SSIP));
        PCB::onePeriodTimeTick();
        PCB::timeSliceCounter++;
        if (PCB::timeSliceCounter>=PCB::running->timeSlice){
            PCB::timeSliceCounter=0;
            PCB::dispatch();
        }
        asm volatile("csrw sepc, %0":: "r"(sepc));
        asm volatile ("csrw sstatus, %0"::"r"(sstatus));

    }
    else if (scause==0x8000000000000009UL){

        int irq = plic_claim();
        if (irq==CONSOLE_IRQ){
            myConsole::getConsole()->handler();
            plic_complete(irq);
        }
        asm volatile("csrw sepc, %0":: "r"(sepc));
        asm volatile ("csrw sstatus, %0"::"r"(sstatus));
    }
    else {

    }

}