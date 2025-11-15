#include "register.h"

boolean loginStatus = false;

void register_userRegister() {
    if (loginStatus) {
        login_showLogin(currentUser.email);
      return;
    }

    if (userList.nEff == u_config_MAXUSERS) {
      v_auth_showRegisterError("Maaf, jumlah user sudah mencapai batas maksimal. Tidak bisa menambahkan user baru.\n");
      return;
    }

    M_user user;
    user = v_auth_showRegister();

    if (!validEmail) {
      return;
    }

    if (!validPassword) {
      return;
    }

    m_user_create(user.email, user.password);
    m_user_clearKesibukan(userList.nEff-1);
    v_auth_showRegisterSuccess(user.email);
}

User register_init() {
    User user;

    currentWord.length = 0;
    currentWord.tabWord[0] = '\0';

    printf("\nMasukkan username: ");
    STARTLINE();

    if (currentWord.length > 255 || currentWord.length == 0) {
        printf("\nMasukkan username yang valid! maksimal panjang username adalah 255\n");
        return user;
    }

    for (int i = 0; i < currentWord.Length; i++) {
      char c = currentWord.TabWord[i];

      if (c == ' ') {
        printf("\nGagal Login! Email tidak boleh terdiri dari hanya spasi atau mengandung spasi\n");
        validEmail = false;
        return user;
      }
    }
}