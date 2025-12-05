#include "../adt/main.h"

List fileKey;
Address currentKey;
boolean hashState;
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

void CreateKey() {
    CreateList(&fileKey);
    for (int i = 1; i <= 250; i++) {
        int* a = malloc(sizeof(int));
        *a = ((i * 21) ^ (i << 3) ^ 0x10) % 95;
        int* b = malloc(sizeof(int));
        *b = ((i * 10) ^ (i << 2) ^ 0x21) % 95;
        InsertFirst(&fileKey, a);
        InsertLast(&fileKey, b);
    }
    Address first = (Address)fileKey.head;
    Address last = first;
    while (last->next != NULL) {
        last = last->next;
    }
    last->next = first;
}

char* Vignere(char plain[], char mode[]) {
    static char result[1000];
    int i = 0;
    while (plain[i] != '\0') {
        unsigned char p = (unsigned char)plain[i];
        int shift = *(int*)(currentKey->info);
        unsigned char c;
        if (StrCmp(mode, "decrypt")) {
            if (p - shift < 32)
                c = (p - shift - 32 + 95) % 95 + 32;
            else
                c = (unsigned char)(p - shift);
        } else if (StrCmp(mode, "encrypt")) {
            if (p + shift > 126)
                c = (p + shift - 32) % 95 + 32;
            else
                c = (unsigned char)(p + shift);
        } else {
            c = p;
        }
        result[i] = (char)c;
        currentKey = currentKey->next;
        i++;
    }
    result[i] = '\0';
    return result;
}

char* Base64Encode(char* str, int len) {
    static const char table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

    static char output[5000];
    int outIndex = 0;

    for (int i = 0; i < len; i += 3) {
        int val = (str[i] << 16);
        if (i + 1 < len)
            val |= (str[i + 1] << 8);
        if (i + 2 < len)
            val |= str[i + 2];

        output[outIndex++] = table[(val >> 18) & 0x3F];
        output[outIndex++] = table[(val >> 12) & 0x3F];
        output[outIndex++] = (i + 1 < len) ? table[(val >> 6) & 0x3F] : '=';
        output[outIndex++] = (i + 2 < len) ? table[val & 0x3F] : '=';
    }

    output[outIndex] = '\0';
    return output;
}

int b64Index(char c) {
    if (c >= 'A' && c <= 'Z')
        return c - 'A';
    if (c >= 'a' && c <= 'z')
        return c - 'a' + 26;
    if (c >= '0' && c <= '9')
        return c - '0' + 52;
    if (c == '+')
        return 62;
    if (c == '/')
        return 63;
    return -1;
}

char* Base64Decode(char* str, int len) {
    static unsigned char output[5000];
    int outIndex = 0;

    for (int i = 0; i + 3 < len; i += 4) {
        int c1 = b64Index(str[i]);
        int c2 = b64Index(str[i + 1]);
        int c3 = (str[i + 2] == '=') ? -1 : b64Index(str[i + 2]);
        int c4 = (str[i + 3] == '=') ? -1 : b64Index(str[i + 3]);

        // bentuk hex
        int val = (c1 << 18) | (c2 << 12);
        if (c3 >= 0)
            val |= (c3 << 6);
        if (c4 >= 0)
            val |= c4;

        output[outIndex++] = (val >> 16) & 0xFF;
        if (str[i + 2] != '=')
            output[outIndex++] = (val >> 8) & 0xFF;
        if (str[i + 3] != '=')
            output[outIndex++] = val & 0xFF;
    }

    output[outIndex] = '\0';
    return (char*)output;
}

char* Encrypt(char plain[]) {
    char base64[2000];
    StrCpy(Base64Encode(plain, StrLen(plain)), base64);
    static char result[2000];
    StrCpy(Vignere(base64, "encrypt"), result);
    return result;
}
char* Decrypt(char cipher[]) {
    char base64[2000];
    StrCpy(Vignere(cipher, "decrypt"), base64);
    static char result[1010];
    StrCpy(Base64Decode(base64, StrLen(base64)), result);
    return result;
}
