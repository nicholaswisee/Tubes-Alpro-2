#include "../adt/main.h"

// ANSI color codes
#define COLOR_RED "\033[0;31m"
#define COLOR_GREEN "\033[0;32m"
#define COLOR_RESET "\033[0m"

void PrintError(const char* message) { printf(COLOR_RED "✗ %s" COLOR_RESET "\n", message); }

void PrintSuccess(const char* message) { printf(COLOR_GREEN "✓ %s" COLOR_RESET "\n", message); }
