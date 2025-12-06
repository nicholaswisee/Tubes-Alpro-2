#include "../adt/main.h"

char configFolder[30];
void Initialize() {
    struct stat info;

    printf("================================================================\n");
    printf("Selamat datang di Blueddit! \n");
    printf("Masukkan folder konfigurasi untuk dimuat : ");
    STARTLINE();
    if (stat(currentWord.tabWord, &info) == 0 && S_ISDIR(info.st_mode)) {
        PrintSuccess("Folder konfigurasi berhasil dimuat.\n");
        StrCpy(currentWord.tabWord, configFolder);
    } else {
        PrintError("[ERROR] : Folder tidak ditemukan.\n");
    }
    printf("================================================================\n");
    hashState = false;
}
