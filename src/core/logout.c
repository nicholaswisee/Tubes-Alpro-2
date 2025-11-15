#include <stdio.h>
#include <string.h>

#include "../adt/user.h"

void logout_userLogout () {
    if (!loginStatus) {
        printf ("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses "
                "Groddit.\n");
        return;
    }

    loginStatus = false;
    memset (&currentUser, 0, sizeof (User));
    printf ("Anda berhasil logout!\n");
}
