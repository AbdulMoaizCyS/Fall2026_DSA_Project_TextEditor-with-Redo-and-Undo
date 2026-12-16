#include "UndoRedo.h"
#include <iostream>
using namespace std;
void UndoRedo::Record(const Command& c) {
    undoStack.push(c);
    redoStack.clear();
}
bool UndoRedo::Undo(TEXT_BUFFER& buffer) {
    Command c;
    if (!undoStack.pop(c)) return false;
    string tmp;
    if (c.type == insert_cmd)       buffer.Delete_line(c.lineno, tmp);
    else if (c.type == delete_cmd)  buffer.Insert_line_at(c.lineno, c.oldText);
    else                            buffer.Edit_line(c.lineno, c.oldText, tmp);
    redoStack.push(c);
    return true;
}
bool UndoRedo::Redo(TEXT_BUFFER& buffer) {
    Command c;
    if (!redoStack.pop(c)) return false;
    string tmp;
    if (c.type == insert_cmd)       buffer.Insert_line_at(c.lineno, c.newText);
    else if (c.type == delete_cmd)  buffer.Delete_line(c.lineno, tmp);
    else                            buffer.Edit_line(c.lineno, c.newText, tmp);
    undoStack.push(c);
    return true;
}
void UndoRedo::ClearAll() {
    undoStack.clear();
    redoStack.clear();
}
bool UndoRedo::CanUndo() const { return !undoStack.isEmpty(); }
bool UndoRedo::CanRedo() const { return !redoStack.isEmpty(); }
void UndoRedo::Show() const {
    cout << "UNDO stack (" << undoStack.getSize() << "):\n";
    undoStack.display();
    cout << "REDO stack (" << redoStack.getSize() << "):\n";
    redoStack.display();
}