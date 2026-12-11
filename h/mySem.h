#ifndef OSSTARI_MYSEM_H
#define OSSTARI_MYSEM_H
#include "syscall_c.hpp"
#include "Scheduler.h"
class mySem{
public:
    mySem(unsigned init): val(init), head(nullptr), tail(nullptr) {}
    void* operator new(size_t n);
    void operator delete(void* p);
    int close();
    void wait();
    void signal();
    void waitN(unsigned n);
    void signalN(unsigned n);
private:
    int val;
    PCB *head, *tail;
    void block();
    void unblock();

};
#endif
