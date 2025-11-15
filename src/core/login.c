#include "../adt/login.h"

#include <stdio.h>

void login_userLogin () {
    if (loginStatus) {
        printf ("Anda sudah login sebagai %s\n", currentUser.username);
        return;
    }
    printf ("Masukkan username:\n");
    STARTLINE ();

    if (currentWord.length == 0) {
        printf ("Username tidak boleh kosong!\n");
        return;
    }

    char username[256];
    for (int i = 0; i < currentWord.length; i++) {
        username[i] = currentWord.tabWord[i];
    }
    username[currentWord.length] = '\0';

    printf ("Masukkan kata sandi:\n");
    STARTLINE ();

    char password[21];
    for (int i = 0; i < currentWord.length; i++) {
        password[i] = currentWord.tabWord[i];
    }
    password[currentWord.length] = '\0';

    UserAddress temp = userList.head;
    boolean found = false;

    while (temp != NULL) {
        if (StrCmp (temp->value.username, username) && StrCmp (temp->value.password, password)) {
            // Login berhasil
            currentUser = temp->value;
            loginStatus = true;
            found = true;
            break;
        }
        temp = temp->next;
    }

    if (found) {
        printf ("\nLogin berhasil, selamat datang di Groddit!\n");
    } else {
        printf ("\nLogin gagal, username atau password yang dimasukkan tidak "
                "valid.\n");
    }
}
