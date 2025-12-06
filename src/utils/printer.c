#include "../adt/main.h"
#include <stdarg.h>

// ANSI color codes
#define COLOR_RED "\033[0;31m"
#define COLOR_GREEN "\033[0;32m"
#define COLOR_RESET "\033[0m"

void PrintError(const char* format, ...) {
    va_list args;
    va_start(args, format);
    printf(COLOR_RED "✗ ");
    vprintf(format, args);
    printf(COLOR_RESET);
    va_end(args);
}

void PrintSuccess(const char* format, ...) {
    va_list args;
    va_start(args, format);
    printf(COLOR_GREEN "✓ ");
    vprintf(format, args);
    printf(COLOR_RESET);
    va_end(args);
}
