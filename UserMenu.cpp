#include "UserMenu.h"
#include "MergeSort.h"
#include "BracketChecker.h"
#include "SearchAndReplace.h"
#include<iostream>
#include<string>
#include<fstream>
#include<cctype>



UserMenu::UserMenu(const std::string& user, const std::string& userRole, UserTable& table)
    : Username(user), Role(userRole), Users(table){
    ExitChoice = (Role == "Admin") ? 17 : 16;
    UntitledCount=0;
}

void UserMenu::DisplayOptions(){
    std::cout << "\n====>TEXT EDITOR WITH UNDO & REDO<====\n";
    std::cout << "====>LOGGED IN AS: " << Username << " (" << Role << ")<====\n";
    std::cout << "--- EDIT ---\n";
    std::cout << "====>PRESS 1 TO INSERT A LINE!<====\n";
    std::cout << "====>PRESS 2 TO EDIT A LINE!<====\n";
    std::cout << "====>PRESS 3 TO APPEND TO A LINE!<====\n";
    std::cout << "====>PRESS 4 TO DELETE A LINE!<====\n";
    std::cout << "====>PRESS 5 TO DISPLAY ALL LINES!<====\n";
    std::cout << "====>PRESS 6 TO UNDO!<====\n";
    std::cout << "====>PRESS 7 TO REDO!<====\n";
    std::cout << "--- TOOLS ---\n";
    std::cout << "====>PRESS 8 TO FIND A WORD!<====\n";
    std::cout << "====>PRESS 9 TO REPLACE A WORD!<====\n";
    std::cout << "====>PRESS 10 TO SORT LINES!(CAN NOT UNDO)<====\n";
    std::cout << "====>PRESS 11 TO CHECK BRACKETS!<====\n";
    std::cout << "--- FILE ---\n";
    std::cout << "====>PRESS 12 TO OPEN A FILE!<====\n";
    std::cout << "====>PRESS 13 TO SAVE!<====\n";
    std::cout << "====>PRESS 14 TO SAVE AS!<====\n";
    std::cout << "====>PRESS 15 TO SEE RECENT FILES!<====\n";
    if(Role == "Admin"){
        std::cout << "--- ADMIN ---\n";
        std::cout << "====>PRESS 16 FOR USER TOOLS!<====\n";
    }
    std::cout << "====>PRESS " << ExitChoice << " TO EXIT!<====\n";
}

int UserMenu::UserInput(){
    DisplayOptions();
    return e.Error_check(1, ExitChoice);
}

void UserMenu::HandleChoice(int choice){
    if(choice == ExitChoice){
        std::cout << "GOODBYE!!!!\n";
        return;
    }
    switch(choice){
        case 1:  InsertLine();       break;
        case 2:  EditLine();         break;
        case 3:  AppendToLine();     break;
        case 4:  DeleteLine();       break;
        case 5:  DisplayAllLines();  break;
        case 6:  Undo();             break;
        case 7:  Redo();             break;
        case 8:  FindWord();         break;
        case 9:  ReplaceWord();      break;
        case 10: SortLines();        break;
        case 11: CheckBrackets();    break;
        case 12: OpenFile();         break;
        case 13: SaveFile();         break;
        case 14: SaveFileAs();       break;
        case 15: ShowRecentFiles();  break;
        case 16: UserTools();        break;   // only reachable by Admin
        case -1: std::cout << "\nINPUT CLOSED. EXITING!!!\n"; break;
    }
}

void UserMenu::Run(){
    int choice;
    do{
        choice = UserInput();
        HandleChoice(choice);
    }while(choice != ExitChoice && choice != -1);
}

void UserMenu::UserTools(){
    if(Role != "Admin"){
        std::cout << "ACCESS DENIED! ADMINS ONLY!\n";
        return;
    }

    std::cout << "\n====>USER TOOLS<====\n";
    std::cout << "====>PRESS 1 TO LIST USERS!<====\n";
    std::cout << "====>PRESS 2 TO DELETE A USER!<====\n";
    std::cout << "====>PRESS 3 TO GO BACK!<====\n";

    int choice = e.Error_check(1, 3);

    if(choice == 1){
        Users.DisplayAll();
    }else if(choice == 2){
        std::string name;
        std::cout << "USERNAME TO DELETE (ENTER TO CANCEL): ";
        if(!std::getline(std::cin, name) || name.empty()){
            return;
        }
        if(name == Username){
            std::cout << "YOU CANNOT DELETE YOUR OWN ACCOUNT!\n";
        }else if(Users.DeleteUser(name)){
            std::cout << "USER DELETED!\n";
        }else{
            std::cout << "USER NOT FOUND!\n";
        }
    }
}

// ===================== HELPERS =====================

int UserMenu::GetLineCount(){
    return Buffer.GetTotal();
}

bool UserMenu::BufferHasLines(){
    if(GetLineCount() == 0){
        std::cout << "THE BUFFER IS EMPTY! INSERT A LINE FIRST!\n";
        return false;
    }
    return true;
}



// shows all lines, then asks for a line number from 1 to the last line; -1 if input is closed
int UserMenu::AskLineNumber(const std::string& action){
    Buffer.Display();
    std::cout << "LINE NUMBER TO " << action << ":\n";
    return e.Error_check(1, GetLineCount());
}

// files are saved as username.name.txt so every user has their own files
std::string UserMenu::MakeFileName(const std::string& name){
    return Username + "." + name + ".txt";
}

// letters, digits and '_' only (so nobody can type a path like ..\other)
bool UserMenu::IsValidFileName(const std::string& name){
    if(name.empty() || name.length() > 30){
        return false;
    }
    for(char ch : name){
        if(!std::isalnum((unsigned char)ch) && ch != '_'){
            return false;
        }
    }
    return true;
}

bool UserMenu::WriteToFile(const std::string& name){
    std::ofstream out(MakeFileName(name).c_str(),std::ios::app);
    if(!out){
        return false;
    }
    int total = GetLineCount();
    for(int i = 1; i <= total; i++){
        out << Buffer.Get_line(i) << "\n";
    }
    return out.good();
}

// ===================== EDIT =====================

void UserMenu::InsertLine(){
    int total = GetLineCount();

    Buffer.Display();

    std::cout << "LINE NUMBER TO INSERT AT (" << total + 1 << " ADDS AT THE END):\n";
    int n = e.Error_check(1, total + 1);
    if(n == -1){
        return;
    }
    std::string text;
    
    std::cout << "PLEASE ENTER THE TEXT YOU WANT TO INSERT: ";
    std::getline(std::cin,text);
    if(text.empty()){
        return;
    }

    if(Buffer.Insert_line_at(n, text)){
        History.Record(Command(insert_cmd, n, "", text));
        std::cout << "LINE INSERTED!\n";
    }else{
        std::cout << "COULD NOT INSERT THE LINE!\n";
    }
}

void UserMenu::EditLine(){
    if(!BufferHasLines()){
        return;
    }
    int n = AskLineNumber("EDIT");
    if(n == -1){
        return;
    }
    std::cout << "CURRENT TEXT: " << Buffer.Get_line(n) << "\n";
    std::string NewText;
    
    std::cout << "PLEASE ENTER THE NEW TEXT: ";
    std::getline(std::cin, NewText);
    if(NewText.empty()){
        return;
    }
    std::string OldText;
    if(Buffer.Edit_line(n, NewText, OldText)){
        History.Record(Command(edit_cmd, n, OldText, NewText));
        std::cout << "LINE EDITED!\n";
    }else{
        std::cout << "COULD NOT EDIT THE LINE!\n";
    }
}

void UserMenu::AppendToLine(){
    if(!BufferHasLines()){
        return;
    }
    int n = AskLineNumber("APPEND TO");
    if(n == -1){
        return;
    }
    std::cout << "CURRENT TEXT: " << Buffer.Get_line(n) << "\n";
    std::string extra;

    std::cout << "ENTER THE TEXT TO ADD AT THE END (TYPE A SPACE FIRST IF YOU WANT ONE): ";
    std::getline(std::cin, extra);
    if(extra.empty()){
        return;
    }

    std::string OldText = Buffer.Get_line(n);
    std::string NewText = OldText + extra;
    if(Buffer.Edit_line(n, NewText)){
        History.Record(Command(edit_cmd, n, OldText, NewText));
        std::cout << "TEXT APPENDED!\n";
    }else{
        std::cout << "COULD NOT APPEND TO THE LINE!\n";
    }
}

void UserMenu::DeleteLine(){
    if(!BufferHasLines()){
        return;
    }
    int n = AskLineNumber("DELETE");
    if(n == -1){
        return;
    }
    std::string OldText;
    if(Buffer.Delete_line(n, OldText)){
        History.Record(Command(delete_cmd, n, OldText, ""));
        std::cout << "LINE DELETED!\n";
    }else{
        std::cout << "COULD NOT DELETE THE LINE!\n";
    }
}

void UserMenu::DisplayAllLines(){
    if(!BufferHasLines()){
        return;
    }
    Buffer.Display();
}

void UserMenu::Undo(){
    if(History.Undo(Buffer)){
        std::cout << "UNDO DONE!\n";
    }else{
        std::cout << "NOTHING TO UNDO!\n";
    }
}

void UserMenu::Redo(){
    if(History.Redo(Buffer)){
        std::cout << "REDO DONE!\n";
    }else{
        std::cout << "NOTHING TO REDO!\n";
    }
}

// ===================== TOOLS =====================

void UserMenu::FindWord(){
    if(!BufferHasLines()){
        return;
    }
    std::string word;
    std::cout << "ENTER THE WORD YOU WANT TO FIND: ";
    std::getline(std::cin, word);
    if(word.empty()){
        return;
    }

    findWord(Buffer, word);
}

void UserMenu::ReplaceWord(){
    if(!BufferHasLines()){
        return;
    }
    std::string OldWord;
    std::string NewWord;
    
    std::cout << "ENTER THE WORD TO REPLACE: ";
    std::getline(std::cin,OldWord);

    if(OldWord.empty()){
        return;
    }

    std::cout << "ENTER THE NEW WORD: ";
    std::getline(std::cin, NewWord);

    if(NewWord.empty()){
        return;
    }

    replaceAll(Buffer, OldWord, NewWord, History);
}

void UserMenu::SortLines(){
    if(GetLineCount() < 2){
        std::cout << "NOTHING TO SORT! YOU NEED AT LEAST 2 LINES!\n";
        return;
    }
    sortLines(Buffer);
    History.ClearAll();      // sorting is not recorded, so old undo steps would be wrong
}

void UserMenu::CheckBrackets(){
    if(!BufferHasLines()){
        return;
    }
    runBracketChecker(Buffer);
}

// ===================== FILE =====================

void UserMenu::OpenFile(){
    std::string name;
    std::cout << "PLEASE ENTER FILE NAME TO OPEN (ENTER TO CANCEL): ";
    std::getline(std::cin, name);
    if(name.empty()){
        return;
    }
    if(!IsValidFileName(name)){
        std::cout << "INVALID FILE NAME! USE LETTERS, DIGITS OR '_' ONLY!\n";
        return;
    }
    std::ifstream in(MakeFileName(name).c_str());
    if(!in){
        std::cout << "FILE NOT FOUND!\n";
        return;
    }
    Buffer.Clear();
    History.ClearAll();
    std::string line;
    while(std::getline(in, line)){
        Buffer.Insert_line_at(GetLineCount() + 1, line);
    }
    CurrentFile = name;
    Recent.addFile(name);
    std::cout << "FILE OPENED! " << GetLineCount() << " LINE(S) LOADED!\n";
}

void UserMenu::SaveFile(){
    if(CurrentFile.empty()){
        UntitledCount++;
        CurrentFile="Untitled"+std::to_string(UntitledCount);
        Recent.addFile(CurrentFile);
    }
    if(WriteToFile(CurrentFile)){
        std::cout << "FILE SAVED!\n";
    }else{
        std::cout << "COULD NOT SAVE THE FILE!\n";
    }
}

void UserMenu::SaveFileAs(){
    std::string name;

    std::cout << "FILE NAME TO SAVE AS (ENTER TO CANCEL): ";
    std::getline(std::cin, name);
    if(name.empty()){
        return;
    }

    if(!IsValidFileName(name)){
        std::cout << "INVALID FILE NAME! USE LETTERS, DIGITS OR '_' ONLY!\n";
        return;
    }
    if(WriteToFile(name)){
        CurrentFile = name;
        Recent.addFile(name);
        std::cout << "FILE SAVED AS " << MakeFileName(name) << "!\n";
    }else{
        std::cout << "COULD NOT SAVE THE FILE!\n";
    }
}

void UserMenu::ShowRecentFiles(){
    Recent.display();
}