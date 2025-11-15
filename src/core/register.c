#include "../adt/register.h"

#include <stdio.h>

// boolean loginStatus = false;

void register_userRegister () {
    if (loginStatus) {
        printf ("Anda tidak dapat melakukan registrasi karena telah login sebagai "
                "%s\n",
                currentUser.username);
        return;
    }

    if (!user_canCreateUser (&userList)) {
        printf ("Maaf, jumlah user sudah mencapai batas maksimal. ");
        return;
    }

    printf ("Masukkan username:\n");
    STARTLINE ();

    if (currentWord.length == 0) {
        printf ("Username tidak boleh kosong!\n");
        return;
    }

    if (currentWord.length > 255) {
        printf ("Username maksimal 255 karakter!\n");
        return;
    }

    // Cek spasi
    for (int i = 0; i < currentWord.length; i++) {
        if (currentWord.tabWord[i] == ' ') {
            printf ("Username tidak boleh mengandung spasi!\n");
            return;
        }
    }

    char username[256];
    for (int i = 0; i < currentWord.length; i++) {
        username[i] = currentWord.tabWord[i];
    }
    username[currentWord.length] = '\0';

    if (user_isUserExist (&userList, username)) {
        printf ("Maaf, username %s sudah terdaftar :(. ", username);
        printf ("Harap pilih username yang lain.\n");
        return;
    }

    printf ("Masukkan kata sandi:\n");
    STARTLINE ();

    if (currentWord.length < 8 || currentWord.length > 20) {
        printf ("Kata sandi harus 8-20 karakter!\n");
        return;
    }

    char password[21];
    for (int i = 0; i < currentWord.length; i++) {
        password[i] = currentWord.tabWord[i];
    }
    password[currentWord.length] = '\0';

    if (user_createUser (username, password, &userList)) {
        printf ("\nAkun dengan username %s berhasil didaftarkan! ", username);
        printf ("Silahkan gunakan perintah LOGIN untuk mengakses fitur-fitur "
                "Groddit\n");
    } else {
        printf ("Gagal membuat user!\n");
    }
}
