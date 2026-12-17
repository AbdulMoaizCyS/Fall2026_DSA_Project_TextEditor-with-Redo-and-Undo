#ifndef USERMENU_H
#define USERMENU_H
#include <string>
#include "INPUTERRORHANDLING.h"
#include "UserTable.h"
#include "TEXTBUFFER.h"
#include "UndoRedo.h"
#include "RecentFiles.h"


class UserMenu{
    ERROR_HANDLER e;
    std::string Username;
    std::string Role;
    UserTable& Users;      // the same table LoginMenu uses (a reference, not a copy)
    int ExitChoice;        // 16 for Editor, 17 for Admin
    TEXT_BUFFER Buffer;    // the lines being edited (Member A)
    UndoRedo History;      // undo and redo stacks (Member B)
    RecentFiles Recent;    // last 5 files (Member D)
    std::string CurrentFile;   // name of the open file (empty if never saved)
    int UntitledCount; //will help in save function

    // helpers used only inside this class

    int AskLineNumber(const std::string& action);
    std::string MakeFileName(const std::string& name);
    bool IsValidFileName(const std::string& name);
    bool WriteToFile(const std::string& name);

    public:
        UserMenu(const std::string& user, const std::string& userRole, UserTable& table);

        void DisplayOptions();
        int UserInput();
        void HandleChoice(int choice);
        void Run();

        int GetLineCount();      // number of lines in the buffer
        bool BufferHasLines();   // prints a message if empty

        void InsertLine();
        void EditLine();
        void AppendToLine();
        void DeleteLine();
        void DisplayAllLines();
        void Undo();
        void Redo();
        void FindWord();
        void ReplaceWord();
        void SortLines();
        void CheckBrackets();
        void OpenFile();
        void SaveFile();
        void SaveFileAs();
        void ShowRecentFiles();
        void UserTools();        // Admin only
};

#endif