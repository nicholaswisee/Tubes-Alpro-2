#ifndef USER_H
#define USER_H

#define MAXUSERS 1000

#include <time.h>
#include "boolean.h"
#include "string.h"
#include "listuser.h"

typedef struct user {
    char user_id[8];
    char username[256];
    char password[20];
    int karma;
    char created_at[20];
} User;

typedef struct Node* Address;
typedef struct Node {
    User value;
    Address next;
} Node;

typedef struct {
    Address head;
} User_list;

extern User_list userList;
extern boolean loginStatus;
extern User currentUser;

/* User */
boolean user_canCreateUser();

void user_createUserId(int IdValue, char result[]);

boolean user_createUser(char username[], char password[], User_list *L);

void user_setCreatedAt(char result[]);

boolean user_isUserExist(User_list *L, char username[]);

int user_parseIdValue(char user_id[]);

/* User_list */
Address listuser_newUser(User value);

void listuser_createUser(User_list *L, User value);

int listuser_countNeff(User_list *L);

User listuser_findLastUser(User_list *L);

#endif