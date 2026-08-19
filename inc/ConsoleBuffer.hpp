#ifndef PROJECT_BASE_BUFFER_HPP
#define PROJECT_BASE_BUFFER_HPP

const static int SIZE = 64;

class ConsoleBuffer {
public:
    void put(char c);
    char get();
    bool isEmpty() const;
    bool isFull() const;

private:
    char data[SIZE];
    int head = 0, tail = 0, count = 0;
};

#endif //PROJECT_BASE_BUFFER_HPP