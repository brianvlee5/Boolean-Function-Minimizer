#include "boolean.h"

void Boolean::print(){
    if(value1 == 1 && value2 == 1) std::cout << "-";
    else if(value1 == 0 && value2 == 1) std::cout << "1";
    else if(value1 == 1 && value2 == 0) std::cout << "0";  
    else std::cout << "x";
}

void Boolean::update(bool v1, bool v2){
    value1 = v1;
    value2 = v2;
}