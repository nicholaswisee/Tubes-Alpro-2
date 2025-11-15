#include "list.h"

#include <stdlib.h>

Address NewNode (ElType value) {
    Address p = (Address)malloc (sizeof (Node));
    if (p != NULL) {
        p->info = value;
        p->next = NULL;
    }
    return p;
}

void CreateList (List* L) { L->head = NULL; }

void InsertFirst (List* L, ElType value) {
    Address p = NewNode (value);
    if (p != NULL) {
        p->next = L->head;
        L->head = p;
    }
}

void InsertLast (List* L, ElType value) {
    Address p = NewNode (value);
    if (p != NULL) {
        if (IsEmpty (*L)) {
            L->head = p;
        } else {
            Address temp = L->head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = p;
        }
    }
}

void DeleteFirst (List* L, ElType* value) {
    if (!IsEmpty (*L)) {
        Address p = L->head;
        if (value != NULL) {
            *value = p->info;
        }
        L->head = L->head->next;
        free (p->info); // TODO : pastiin semua infonya pake malloc
        free (p);
    }
}

void DeleteLast (List* L, ElType* value) {
    if (!IsEmpty (*L)) {
        Address p = L->head;
        Address q = NULL;
        while (p->next != NULL) {
            q = p;
            p = p->next;
        }

        if (value != NULL) {
            *value = p->info;
        }

        if (q == NULL) {
            L->head = NULL;
        } else {
            q->next = NULL;
        }
        free (p->info); // TODO : pastiin semua infonya pake malloc
        free (p);
    }
}

boolean IsEmpty (List L) { return L.head == NULL; }

int Length (List L) {
    Address p = L.head;
    int ctr = 0;
    while (p != NULL) {
        ctr++;
        p = p->next;
    }
    return ctr;
}

void ListLambda (List L, void (*func) (ElType)) {
    Address p = L.head;
    while (p != NULL) {
        func (p->info);
        p = p->next;
    }
}
