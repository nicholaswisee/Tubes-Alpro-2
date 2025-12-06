#include "../adt/main.h"

void UserLogout() {
    if (!loginStatus) {
        PrintError("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses "
                   "Groddit.\n");
        return;
    }

    loginStatus = false;

    currentUser.user_id[0] = '\0';
    currentUser.username[0] = '\0';
    currentUser.password[0] = '\0';
    currentUser.karma = 0;
    currentUser.created_at[0] = '\0';

    PrintSuccess("Anda berhasil logout!\n");
}
