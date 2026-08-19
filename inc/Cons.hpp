#ifndef PROJECT_BASE_CONSOLE_HPP
#define PROJECT_BASE_CONSOLE_HPP

#include "ConsoleBuffer.hpp"
#include "Sem.hpp"

class Cons {
public:
    static Cons& getInstance() {
        static Cons instance;
        return instance;
    }
    void putc(char c);
    char getc();
    void consoleHandler();

private:
    ConsoleBuffer inputBuffer;
    ConsoleBuffer outputBuffer;
    Sem* outputSpaceAvailable;
    Sem* inputItemAvailable;
    Cons();
};

#endif //PROJECT_BASE_CONSOLE_HPP