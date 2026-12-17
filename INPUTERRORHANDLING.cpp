#include "INPUTERRORHANDLING.h"
#include<iostream>
#include<string>
#include<cctype>

int ERROR_HANDLER::Error_check(int min, int max){

    bool valid;
    int number=0;
    std::string input;

    do{
        valid=true;

        std::cout << "ENTER A NUMBER BETWEEN " << min << '&'<<max << ":\n";
        if(!std::getline(std::cin, input)){
            return -1;
        }
        if(input.empty() || input.length()>5){
            valid=false;
        }
        if(valid){
            for(char c:input){
                if(!std::isdigit(c)){
                    valid=false;
                    break;
                }
            }
        }

        if(valid){
            number=std::stoi(input);
            if(number<min || number>max){
                valid = false;
            }
        }

        if(!valid){
            std::cout << "INVALID CHOICE! PLEASE TRY AGAIN!\n";
        }
        

    }while(!valid);

    return number;
    
}
