#ifndef HASHING_H
#define HASHING_H

extern List fileKey;
extern Address currentKey;
extern boolean hashState;
uint64_t RotateLeft(uint64_t x, uint64_t n);
char* HashToStr(uint64_t hash);
char* Hashing(char pass[], char salt[]);
void CreateKey();
char* Vignere(char plain[], char mode[]);
char* Base64Encode(char* str, int len);
int b64Index(char c);
char* Base64Decode(char* str, int len);
char* Encrypt(char plain[]);
char* Decrypt(char cipher[]);
#endif
