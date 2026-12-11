#include "../h/syscall_cpp.hpp"
void* operator new(size_t n){
    return mem_alloc(n);
}

void* operator new[](size_t n){
    return mem_alloc(n);
}

void operator delete(void* p) {
    mem_free(p);
}

void operator delete[](void* p)  {
    mem_free(p);
}
Thread::Thread(void (*body)(void *), void *arg) {
    this->body=body;
    this->arg=arg;
    this->myHandle= nullptr;
}
Thread::Thread() {
    this->body= nullptr;
    this->arg= nullptr;
    this->myHandle= nullptr;
}
Thread::~Thread() noexcept {}
int Thread::start() {
    if (body!= nullptr) return thread_create(&myHandle,  body, arg);
    else return thread_create(&myHandle, runWrapper, this);
}
void Thread::dispatch() {
    thread_dispatch();
}
int Thread::sleep(time_t time) {
    return time_sleep(time);
}
void Thread::runWrapper(void* arg){
    Thread *thread= (Thread*)arg;
    thread->run();
}


Semaphore::Semaphore(unsigned init) {
    sem_open(&myHandle, init);
}
Semaphore::~Semaphore() {
    sem_close(myHandle);
}
int Semaphore::wait() { return sem_wait(myHandle); }
int Semaphore::signal() { return sem_signal(myHandle); }
PeriodicThread::PeriodicThread(time_t period): Thread(), period(period){}
void PeriodicThread::terminate() {
    period=0;
}
void PeriodicThread::run() {
    while (period>0){
        periodicActivation();
        time_sleep(period);
    }
}

char Console::getc() { return ::getc(); }
void Console::putc(char c) { ::putc(c); }