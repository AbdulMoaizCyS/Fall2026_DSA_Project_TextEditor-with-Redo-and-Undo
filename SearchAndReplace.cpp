#include "SearchAndReplace.h"
#include <iostream>
#include <string>

using namespace std;

void findWord(TEXT_BUFFER& buf, const string& word) {
    if (word.empty()) {
        cout << "Please enter a word to search." << endl;
        return;
    }
    int total = buf.GetTotal();
    bool found = false;
    for (int i = 1; i <= total; i++) {
        if (buf.Get_line(i).find(word) != string::npos) {
            cout << "Found on line " << i << endl;
            found = true;
        }
    }
    if (!found) {
        cout << "\"" << word << "\" not found." << endl;
    }
}

// Ek line mein har oldWord ko newWord se badal do
string replaceInLine(string line, const string& oldWord, const string& newWord) {
    size_t pos = 0;
    while ((pos = line.find(oldWord, pos)) != string::npos) {
        line.replace(pos, oldWord.length(), newWord);
        pos += newWord.length();   // aage barho, warna infinite loop
    }
    return line;
}

// Har line mein oldWord ko newWord se badlo. Har badli hui line Record() hoti hai.
void replaceAll(TEXT_BUFFER& buf, const string& oldWord, const string& newWord, UndoRedo& undo) {
    if (oldWord.empty()) {
        cout << "Please enter a word to replace." << endl;
        return;
    }
    int total = buf.GetTotal();
    int changed = 0;
    for (int i = 1; i <= total; i++) {
        string oldLine = buf.Get_line(i);
        if (oldLine.find(oldWord) == string::npos) continue;

        string newLine = replaceInLine(oldLine, oldWord, newWord);
        if (buf.Edit_line(i, newLine)) {                      // record only if the edit worked
            undo.Record(Command(edit_cmd, i, oldLine, newLine));
            changed++;
        }
    }
    cout << "Replaced in " << changed << " line(s)." << endl;
}
