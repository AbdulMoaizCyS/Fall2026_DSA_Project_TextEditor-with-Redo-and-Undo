#ifndef UNDOREDO_H
#define UNDOREDO_H
#include "CommandStack.h"
#include "TEXTBUFFER.h"
class UndoRedo {
    public:
    void Record(const Command& c);
    bool Undo(TEXT_BUFFER& buffer);
    bool Redo(TEXT_BUFFER& buffer);
    void ClearAll();
    bool CanUndo() const;
    bool CanRedo() const;
    void Show() const;
    private:
    CommandStack UndoStack;
    CommandStack RedoStack;
};
#endif