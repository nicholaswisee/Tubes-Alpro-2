#include "../adt/main.h"


void Initialize(){
    struct stat info;

    printf("================================================================\n");
    printf("Selamat datang di Groddit! \n");
    printf("Masukkan folder konfigurasi untuk dimuat : ");
    STARTWORD();
    printf("%s\n",currentWord.TabWord);
    if (stat(currentWord.TabWord,&info)==0 && S_ISDIR(info.st_mode)){
        printf("Folder konfigurasi berhasil dimuat.\n");
    }
    else{
        printf("[ERROR] : Folder tidak ditemukan.\n");
    }
    printf("================================================================\n");
}