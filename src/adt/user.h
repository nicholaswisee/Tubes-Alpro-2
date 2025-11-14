#ifndef USER_H
#define USER_H

#define MAXUSERS 100

#include <time.h>
#include "boolean.h"
#include "string.h"

typedef struct user {
    char user_id[8];
    char username[256];
    char password[20];
    int karma;
    time_t created_at[1];
} User;

typedef struct list_user {
  User users[MAXUSERS];
  int nEff;
} User_list;

extern User_list userList;
extern User users[MAXUSERS];

boolean user_canCreateUser();

void user_createUserId(int IdValue, char result[]);

boolean user_createUser(char username[], char password[]);

boolean user_isUserExist(char username[]);

#endif