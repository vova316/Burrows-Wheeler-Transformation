#include "bwt.h"
#include <iostream>


int main(){
    auto code = BWT::encode("bananabar");
    std::cout << code.first << " " << code.second
              << std::endl;
    std::cout << BWT::decode(code.first, code.second)
              << std::endl;
}


