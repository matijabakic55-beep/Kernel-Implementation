#include "../h/Cons.hpp"

Cons::Cons() {
    inputItemAvailable = Sem::createSem(0);
    outputSpaceAvailable = Sem::createSem(SIZE);
}

void Cons::putc(char c) {
    outputSpaceAvailable->wait(1);
    outputBuffer.put(c);
    char volatile status = *((char*)CONSOLE_STATUS);
    while ((status & CONSOLE_TX_STATUS_BIT) && !outputBuffer.isEmpty()) {
        c = outputBuffer.get();
        *((char*)CONSOLE_TX_DATA) = c;
        outputSpaceAvailable->signal(1);
        status = *((char*)CONSOLE_STATUS);
    }
}

char Cons::getc() {
    inputItemAvailable->wait(1);
    char character = inputBuffer.get();
    return character;
}

void Cons::consoleHandler() {
    char volatile status = *((char*)CONSOLE_STATUS);
    while ((CONSOLE_RX_STATUS_BIT & status) && !inputBuffer.isFull()) {
        char volatile c = *((char*)CONSOLE_RX_DATA);
        inputBuffer.put(c);
        inputItemAvailable->signal(1);
        status = *((char*)CONSOLE_STATUS);
    }

    status = *((char*)CONSOLE_STATUS);
    while ((status & CONSOLE_TX_STATUS_BIT) && !outputBuffer.isEmpty()) {
        char c = outputBuffer.get();
        *((char*)CONSOLE_TX_DATA) = c;
        outputSpaceAvailable->signal(1);
        status = *((char*)CONSOLE_STATUS);
    }
}