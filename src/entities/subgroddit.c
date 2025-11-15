#include "subgroddit.h"

List subgroddits;

Subgroddit* CreateSubgroddit (const char* id, const char* name) {
    Subgroddit* newSubgroddit = (Subgroddit*)malloc (sizeof (Subgroddit));
    if (newSubgroddit != NULL) {
        StrNCpy (id, newSubgroddit->subgrodditId, sizeof (newSubgroddit->subgrodditId));
        StrNCpy (name, newSubgroddit->name, sizeof (newSubgroddit->name));
        newSubgroddit->posts.head = NULL; // Initialize the posts list
    }
    return newSubgroddit;
}

Subgroddit* FindSubgroddit (const char* name) {
    Address current = subgroddits.head;
    while (current != NULL) {
        Subgroddit* s = (Subgroddit*)current->info;
        if (StrCmp (s->name, name) == true) {
            return s;
        }
        current = current->next;
    }
    return NULL;
}

Subgroddit* GetSubgrodditById (const char* id) {
    Address current = subgroddits.head;
    while (current != NULL) {
        Subgroddit* s = (Subgroddit*)current->info;
        if (StrCmp (s->subgrodditId, (char*)id)) {
            return s;
        }
        current = current->next;
    }
    return NULL;
}

void InsertSubgroddit (Subgroddit* s) {
    if (s == NULL) {
        return;
    }
    InsertLast (&subgroddits, (ElType)s);
}

boolean DeleteSubgroddit (const char* name) {
    Address current = subgroddits.head;
    Address prev = NULL;
    while (current != NULL) {
        Subgroddit* s = (Subgroddit*)current->info;
        if (StrCmp (s->name, name) == true) {
            // Found the subgroddit to delete
            if (prev == NULL) {
                // Deleting head
                subgroddits.head = current->next;
            } else {
                prev->next = current->next;
            }
            free (s);       // Free the subgroddit memory
            free (current); // Free the node memory
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false; // Not found
}

boolean SubgrodditExists (const char* name) { return FindSubgroddit (name) != NULL; }
