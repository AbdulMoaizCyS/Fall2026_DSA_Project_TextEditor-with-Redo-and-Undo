#include "RecentFiles.h"
#include <iostream>
#include <string>

using namespace std;

RecentFiles::RecentFiles() {
    front = 0;
    count = 0;
}

bool RecentFiles::isEmpty() {
    return count == 0;
}

bool RecentFiles::isFull() {
    return count == RECENT_SIZE;
}

void RecentFiles::addFile(string name) {
    if (isFull()) {
        front = (front + 1) % RECENT_SIZE;
        count--;
    }
    int rear = (front + count) % RECENT_SIZE;
    files[rear] = name;
    count++;
}

void RecentFiles::display() {
    if (isEmpty()) {
        cout << "No recent files." << endl;
        return;
    }
    cout << "Recent files:" << endl;
    for (int i = 0; i < count; i++) {
        int idx = (front + count - 1 - i) % RECENT_SIZE;
        cout << i + 1 << ". " << files[idx] << endl;
    }
}

