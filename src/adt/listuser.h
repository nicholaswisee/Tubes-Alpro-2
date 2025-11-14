#ifndef LISTUSER_H
#define LISTUSER_H

#define MAXUSERS 100

#include <time.h>
#include <stdlib.h>
#include "boolean.h"
#include "string.h"
#include "user.h"
// #include "list.h"

typedef struct Node* Address;
typedef struct Node {
    User value;
    Address next;
} Node;

typedef struct {
    Address head;
} User_list;

extern User_list userList;
// extern User users[MAXUSERS];

Address listuser_newUser(User value);

void listuser_createUser(User_list *L, User value);

int listuser_countNeff(User_list *L);

User listuser_findLastUser(User_list *L);

#endif