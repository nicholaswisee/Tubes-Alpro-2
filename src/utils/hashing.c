#include "../adt/main.h"

uint64_t RotateLeft(uint64_t x, uint64_t n) { return (x << n) | (x >> (64 - n)); }

char* HashToStr(uint64_t hash) {
    static char output[17];
    sprintf(output, "%016lX", hash);
    for (int i = 0; i < 16; i++) {
        output[i] = ToLower(output[i]);
    }
    return output;
}
char* Hashing(char pass[], char salt[]) {
    static char newPass[270];
    sprintf(newPass, "%s%s", pass, salt);
    uint64_t state = 0xDEADBEEFDEADBEEF;
    int i = 0;
    while (newPass[i] != '\0') {
        state ^= newPass[i];
        state = RotateLeft(state, 3);
        state ^= 0xFEEDDEADDEEFEADD;
        state = RotateLeft(state, 2);
        state += 0x911CAADDDDCDAAAD;
        i++;
    }
    return HashToStr(state);
}
