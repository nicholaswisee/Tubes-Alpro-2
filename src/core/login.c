#include "login.h"

boolean loginStatus = false;

void login_userLogin() {
  if (loginStatus) {
    login_showLogin(currentUser.email);
    return;
  }

  M_user user = v_auth_showLogin();
  bool foundUser = false;

  for (int i = 0; i < userList.nEff; i++) {
    if (string_is_equal(user.email, userList.users[i].email) && string_is_equal(user.password, userList.users[i].password)) {
      foundUser = true;
      currentUser.id = userList.users[i].id;
      currentUser.email[0] = '\0';
      // copy email
      for (int j = 0; j < string_length(user.email); j++) {
        currentUser.email[j] = user.email[j];
      }
      break;
    }
  }

  if (foundUser) {
    loginStatus = true;
    v_auth_showLoginSuccess(currentUser.email);
  } else {
    v_auth_showLoginError("Login gagal, email atau password yang dimasukkan tidak valid.\n");
  }
}

User login_showLogin() {
    User user;

    currentWord.length = 0;
    currentWord.tabWord[0] = '\0';

    printf("\nMasukkan username: ");
    STARTLINE();

    if (currentWord.length > 255) {
      printf("\nCharacter limit exceed!\n");
      validEmail = false;
      return user;
    }

    if (currentWord.Length == 0) {
      printf("\nGagal Login! Email tidak boleh kosong\n");
      validEmail = false;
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
