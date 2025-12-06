#ifndef PRINTER_H
#define PRINTER_H

// Print error message in red with ✗ symbol (supports printf-style formatting)
void PrintError(const char* format, ...);

// Print success message in green with ✓ symbol (supports printf-style formatting)
void PrintSuccess(const char* format, ...);

#endif
