#include "../h/ConsoleBuffer.hpp"

void ConsoleBuffer::put(char c) {
    data[tail] = c;
    tail = (tail + 1) % SIZE;
    count++;
}

char ConsoleBuffer::get() {
    char c = data[head];
    head = (head + 1) % SIZE;
    count--;
    return c;
}

bool ConsoleBuffer::isEmpty() const {
    return count == 0;
}

bool ConsoleBuffer::isFull() const {
    return count == SIZE;
}