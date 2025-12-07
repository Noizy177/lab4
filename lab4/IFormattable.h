#pragma once
#include <string>

class IFormattable {
public:
    virtual std::string format() const = 0;
    virtual ~IFormattable() = default;
};
