#ifndef OSSTARI_MYCONSOLE_H
#define OSSTARI_MYCONSOLE_H
#include "IOBuffer.h"
class myConsole{
public:
    myConsole(const myConsole&) = delete;
    myConsole& operator=(const myConsole&) = delete;
    static myConsole* getConsole();
    void put(char c);
    char get();
    void handler();
private:
    myConsole():itemAvailable(nullptr), spaceAvailable(nullptr){}
    static myConsole console;
    IOBuffer *inputBuffer;
    IOBuffer *outputBuffer;
    mySem *itemAvailable;
    mySem *spaceAvailable;
};
#endif
