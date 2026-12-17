#include <iostream>
#include "LoginMenu.h"
#include "UserMenu.h"

int main(){
    LoginMenu login;
    if(!login.run()){
        return 0;                    // login failed or the user chose exit
    }
    UserMenu menu(login.GetUsername(), login.GetRole(), login.GetUsers());
    menu.Run();
    return 0;
}