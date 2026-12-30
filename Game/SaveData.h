#pragma once

#include <istream>

inline bool ReadUnsigned(std::istream& in, unsigned int& value)
{
    in >> std::ws;
    return in.peek() != '-' && static_cast<bool>(in >> value);
}
