#include "adt/main.h"

int main() {
    Initialize();
    do {
        STARTCMD();
    } while (!str_cmp("quit",currentWord.TabWord));
    ClosePita();
    return 0;
}