#ifndef LIST_H
#define LIST_H

#include "boolean.h"

typedef void* ElType;

typedef struct Node* Address;
typedef struct Node {
    ElType info;
    Address next;
} Node;

typedef struct {
    Address head;
} List;

Address NewNode (ElType val);

void CreateList (List* L);

void InsertFirst (List* L, ElType val);

void InsertLast (List* L, ElType val);

void DeleteFirst (List* L, ElType* val);

void DeleteAll (List* L, ElType* val);

boolean IsEmpty (List L);

int Length (List L);

void ListLambda (List L, void (*func) (ElType));

#endif
