#ifndef RECENTFILES_H
#define RECENTFILES_H

#include <string>

const int RECENT_SIZE = 5;

class RecentFiles {
    std::string files[RECENT_SIZE];
    int front;
    int count;

public:
    RecentFiles();
    bool isEmpty();
    bool isFull();
    void addFile(std::string name);
    void display();
};

#endif
