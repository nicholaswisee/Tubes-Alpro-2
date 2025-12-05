#include "../adt/main.h"

// boolean loginStatus = false;

void UserRegister() {
    if (loginStatus) {
        PrintError("Anda tidak dapat melakukan registrasi karena telah login sebagai "
                   "%s\n",
                   currentUser.username);
        return;
    }

    if (!CanCreateUser(&userList)) {
        PrintError("Maaf, jumlah user sudah mencapai batas maksimal. ");
        return;
    }

    printf("Masukkan username:\n");
    STARTLINE();

    if (currentWord.length == 0) {
        PrintError("Username tidak boleh kosong!\n");
        return;
    }

    if (currentWord.length > 255) {
        PrintError("Username maksimal 255 karakter!\n");
        return;
    }

    for (int i = 0; i < currentWord.length; i++) {
        if (currentWord.tabWord[i] == ' ') {
            PrintError("Username tidak boleh mengandung spasi!\n");
            return;
        }
    }

    char username[256];
    for (int i = 0; i < currentWord.length; i++) {
        username[i] = currentWord.tabWord[i];
    }
    username[currentWord.length] = '\0';

    if (IsUserExist(&userList, username)) {
        PrintError("Maaf, username %s sudah terdaftar :(. ", username);
        PrintError("Harap pilih username yang lain.\n");
        return;
    }

    printf("Masukkan kata sandi:\n");
    STARTLINE();

    if (currentWord.length < 8 || currentWord.length > 20) {
        PrintError("Kata sandi harus 8-20 karakter!\n");
        return;
    }

    char password[20];
    if (hashState)
        StrCpy(Hashing(currentWord.tabWord, username), password);
    else
        StrCpy(currentWord.tabWord, password);

    if (CreateUser(username, password, &userList)) {
        PrintSuccess("\nAkun dengan username %s berhasil didaftarkan! ", username);
        printf("Silahkan gunakan perintah LOGIN untuk mengakses fitur-fitur "
               "Groddit\n");
        CreateSocialDummy(FindLastUser(&userList).user_id);
    } else {
        PrintError("Gagal membuat user!\n");
    }
}
