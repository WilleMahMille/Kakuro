#ifndef COLORS_H
#define COLORS_H

#include <string>

namespace Color {
    // Regular Colors
    static const char* const Reset  = "\033[0m";
    static const char* const Black  = "\033[30m";
    static const char* const Red    = "\033[31m";
    static const char* const Green  = "\033[32m";
    static const char* const Yellow = "\033[33m";
    static const char* const Blue   = "\033[34m";
    static const char* const Magenta = "\033[35m";
    static const char* const Cyan   = "\033[36m";
    static const char* const White  = "\033[37m";

    // Bold Colors
    static const char* const BoldRed    = "\033[1;31m";
    static const char* const BoldGreen  = "\033[1;32m";
    static const char* const BoldYellow = "\033[1;33m";
}

#endif
