#include"CommandStack.h"
#include<iostream>
using namespace std;
CommandStack::CommandStack(){
    top = nullptr;
    size = 0;
}
CommandStack::~CommandStack(){
    clear();
}
void CommandStack::push(const Command& c){
    CommandNode* newNode = new CommandNode(c);
    newNode->next = top;
    top = newNode;
    size++;
}
bool CommandStack::pop(Command& out){
    if(isEmpty())return false;
    CommandNode* temp = top;
    out = temp->data;
    top = top->next;
    delete temp;
    size--;
    return true;

}
bool CommandStack::peek(Command& out)const{
    if(isEmpty())return false;
    out = top->data;
    return true;
}
bool CommandStack::isEmpty()const{
    return top==nullptr;
}
int CommandStack::getSize()const{
    return size;
}
void CommandStack::clear(){
    while(top!=nullptr){
        CommandNode* temp = top;
        top = top->next;
        delete temp;
    }
    size = 0;
}
void CommandStack::display()const{
    if(isEmpty()){cout<<"(empty)\n";return;}
    CommandNode* cur = top;
    while(cur!= nullptr){
        cout<<"  "<<cur->data.typeName()
            <<" line "<<cur->data.lineno
            <<" old=\""<<cur->data.oldText<<"\""
            <<" new=\""<<cur->data.newText<<"\"\n";
            cur = cur->next;
    }
}