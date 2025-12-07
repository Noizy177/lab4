#pragma once
#include "IFormattable.h"
#include <iostream>

inline void prettyPrint(const IFormattable& obj) {
    std::cout << obj.format() << std::endl;
}
