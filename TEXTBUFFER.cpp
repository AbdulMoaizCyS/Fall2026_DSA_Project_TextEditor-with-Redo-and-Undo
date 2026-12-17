#include "TEXTBUFFER.h"
#include <iostream>
using namespace std;

TEXT_BUFFER::TEXT_BUFFER() {
    head = nullptr;
    tail = nullptr;
    Totalentries = 0;
}

TEXT_BUFFER::~TEXT_BUFFER() {
    Clear();
}

void TEXT_BUFFER::Clear() {
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
    tail = nullptr;
    Totalentries = 0;
}

bool TEXT_BUFFER::Insert_line_at(int n, const string& line) {
    if (n < 1 || n > Totalentries + 1) {
        return false;                     // no cout here, the caller prints its own message
    }

    Node* newNode = new Node();
    newNode->line = line;
    newNode->next = nullptr;
    newNode->prev = nullptr;

    if (n == 1) {                         // insert at the front
        newNode->next = head;
        if (head != nullptr) {
            head->prev = newNode;
        }
        head = newNode;
        if (tail == nullptr) {            // list was empty
            tail = newNode;
        }
    } else {                              // insert after line n-1
        Node* current = head;
        for (int i = 0; i < n - 2; i++) {
            current = current->next;
        }
        newNode->next = current->next;
        newNode->prev = current;
        if (current->next != nullptr) {
            current->next->prev = newNode;
        }
        current->next = newNode;
        if (newNode->next == nullptr) {   // inserted at the end
            tail = newNode;
        }
    }

    Totalentries++;
    return true;
}

bool TEXT_BUFFER::Edit_line(int index, const string& newLine, string& oldLine) {
    if (index < 1 || index > Totalentries) {
        return false;
    }

    Node* current = head;
    for (int i = 0; i < index - 1; i++) {
        current = current->next;
    }
    oldLine = current->line;
    current->line = newLine;
    return true;
}

bool TEXT_BUFFER::Delete_line(int index, string& oldLine) {
    if (index < 1 || index > Totalentries) {
        return false;
    }

    Node* current = head;
    for (int i = 0; i < index - 1; i++) {
        current = current->next;
    }
    oldLine = current->line;

    if (current->prev != nullptr) {
        current->prev->next = current->next;
    } else {
        head = current->next;
    }

    if (current->next != nullptr) {
        current->next->prev = current->prev;
    } else {
        tail = current->prev;
    }

    delete current;
    Totalentries--;
    return true;
}

bool TEXT_BUFFER::Edit_line(int index, const string& newLine) {
    string dummy;
    return Edit_line(index, newLine, dummy);
}

string TEXT_BUFFER::Get_line(int index) {
    if (index < 1 || index > Totalentries) {
        return "";                        // bad line number gives an empty string
    }

    Node* current = head;
    for (int i = 0; i < index - 1; i++) {
        current = current->next;
    }
    return current->line;
}

void TEXT_BUFFER::Display() {
    if (Totalentries == 0) {
        cout << "Buffer is Empty" << endl;
        return;
    }
    Node* current = head;
    int num = 1;
    while (current != nullptr) {
        cout << num << ": " << current->line << endl;
        current = current->next;
        num++;
    }
}

int TEXT_BUFFER::GetTotal() {
    return Totalentries;
}
