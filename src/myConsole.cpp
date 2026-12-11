#include "../h/mySem.h"
#include "../h/myConsole.h"

myConsole myConsole::console;
myConsole* myConsole::getConsole(){
    static bool initialized = false;
    if (!initialized){
        console.inputBuffer=new IOBuffer();
        console.outputBuffer=new IOBuffer();
        console.itemAvailable = new mySem(0);
        console.spaceAvailable = new mySem(IOBuffer::BUFFER_SIZE);
        initialized = true;
    }
    return &console;
}


void myConsole::put(char c){
    spaceAvailable->wait();
    outputBuffer->putIntoBuffer(c);
    if (*(volatile uint8 *)CONSOLE_STATUS & CONSOLE_TX_STATUS_BIT){
        char ch=outputBuffer->takeFromBuffer();
        *(volatile char*) CONSOLE_TX_DATA = ch;
        spaceAvailable->signal();
    }
}
char myConsole::get() {
    itemAvailable->wait();
    if (inputBuffer->isEmpty()) return EOF;
    return inputBuffer->takeFromBuffer();
}

void myConsole::handler() {

    while (*(volatile uint8*)CONSOLE_STATUS & CONSOLE_RX_STATUS_BIT){
        char c= *(char*)CONSOLE_RX_DATA;
        if (!inputBuffer->isFull()){
            inputBuffer->putIntoBuffer(c);
            itemAvailable->signal();
        }
    }
    if (*(volatile uint8*)CONSOLE_STATUS & CONSOLE_TX_STATUS_BIT && !outputBuffer->isEmpty()){
        char c=outputBuffer->takeFromBuffer();
        *(volatile char*)CONSOLE_TX_DATA=c;
        spaceAvailable->signal();
    }

}