#include "../adt/main.h"

void UserLogin() {
    if (loginStatus) {
        printf("Anda sudah login sebagai %s\n", currentUser.username);
        return;
    }
    printf("Masukkan username:\n");
    STARTLINE();

    if (currentWord.length == 0) {
        PrintError("Username tidak boleh kosong!\n");
        return;
    }

    char username[256];
    for (int i = 0; i < currentWord.length; i++) {
        username[i] = currentWord.tabWord[i];
    }
    username[currentWord.length] = '\0';

    printf("Masukkan kata sandi:\n");
    STARTLINE();

    char password[20];
    if (hashState)
        StrCpy(Hashing(currentWord.tabWord, username), password);
    else
        StrCpy(currentWord.tabWord, password);
    UserAddress temp = userList.head;
    boolean found = false;

    while (temp != NULL) {
        if (StrCmp(temp->value.username, username) && StrCmp(temp->value.password, password)) {
            // Login berhasil
            currentUser = temp->value;
            loginStatus = true;
            found = true;
            break;
        }
        temp = temp->next;
    }

    if (found) {
        // PrintSuccess("Login berhasil, selamat datang di Blueddit!\n");
        showUserLogin();
    } else {
        PrintError("Login gagal, username atau password yang dimasukkan tidak "
                   "valid.\n");
    }
}
