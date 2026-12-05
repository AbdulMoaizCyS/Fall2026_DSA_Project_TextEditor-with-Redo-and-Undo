#ifndef COMMANDSTACK_H
#define COMMANDSTACK_H
#include"Command.h"
class CommandNode{
    public:
    Command data;
    CommandNode* next;
    CommandNode(const Command& c){
        data = c;
        next = nullptr;
    }
};
class CommandStack{
    public:
    CommandStack();
    ~CommandStack();
    CommandStack(const CommandStack&) = delete;
    CommandStack& operator=(const CommandStack&) = delete;
    void push(const Command& c);
    bool pop(Command& out);
    bool peek(Command& out)const;
    bool isEmpty() const;
    int getSize()const;
    void clear();
    void display()const;
    private:
    CommandNode* top;
    int size;
};
#endif