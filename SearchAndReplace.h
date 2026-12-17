#ifndef SEARCHANDREPLACE_H
#define SEARCHANDREPLACE_H

#include <string>
#include "TEXTBUFFER.h"   
#include "UndoRedo.h"    

void findWord(TEXT_BUFFER& buf, const std::string& word);
std::string replaceInLine(std::string line, const std::string& oldWord, const std::string& newWord);
void replaceAll(TEXT_BUFFER& buf, const std::string& oldWord, const std::string& newWord, UndoRedo& undo);

#endif
