#ifndef COMMAND_H
#define COMMAND_H
#include <string>
enum CommandType {insert_cmd,edit_cmd,delete_cmd};
class Command {
    public:
    CommandType type;
    int lineno;
    std::string oldText;
    std::string newText;
    Command();
    Command(CommandType t,int line,const std::string& oldT,const std::string& newT);
    std::string typeName() const;
};
#endif