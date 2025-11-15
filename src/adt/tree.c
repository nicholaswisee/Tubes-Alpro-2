#include "tree.h"

#include <stdlib.h>

void CreateTree (Tree* T) { T->root = NULL; }

TreeAddress NewTreeNode (ElType value) {
    TreeAddress p = (TreeAddress)malloc (sizeof (TreeNode));
    if (p != NULL) {
        p->info = value;
        p->first = NULL;
        p->next = NULL;
    }
    return p;
}

void AddChild (TreeAddress parent, TreeAddress child) {
    if (parent == NULL || child == NULL)
        return;

    if (parent->first == NULL) {
        parent->first = child;
    } else {
        TreeAddress temp = parent->first;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = child;
    }
}

void DeleteSubtree (TreeAddress node) {
    if (node == NULL)
        return;

    TreeAddress p = node->first;
    while (p != NULL) {
        TreeAddress q = p->next;
        DeleteSubtree (p);
        p = q;
    }
    free (node->info); // TODO : Semua info HARUS malloc (PASTIIN ULANG)
    free (node);
}

boolean IsTreeEmpty (Tree T) { return T.root == NULL; }

void TreeLambda (TreeAddress node, void (*func) (ElType)) {
    if (node == NULL || func == NULL)
        return;

    func (node->info);

    TreeAddress p = node->first;
    while (p != NULL) {
        TreeLambda (p, func);
        p = p->next;
    }
}
