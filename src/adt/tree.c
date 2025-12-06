#include "main.h"

void CreateTree(Tree* T) { T->root = NULL; }

TreeAddress NewTreeNode(ElType value) {
    TreeAddress p = (TreeAddress)malloc(sizeof(TreeNode));
    if (p != NULL) {
        p->info = value;
        p->first = NULL;
        p->next = NULL;
    }
    return p;
}

void AddChild(TreeAddress parent, TreeAddress child) {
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

void DeleteSubtree(TreeAddress node) {
    if (node == NULL)
        return;

    TreeAddress p = node->first;
    while (p != NULL) {
        TreeAddress q = p->next;
        DeleteSubtree(p);
        p = q;
    }
    free(node->info); // TODO : Semua info HARUS malloc (PASTIIN ULANG)
    free(node);
}

boolean IsTreeEmpty(Tree T) { return T.root == NULL; }

void DetachTreeNode(TreeAddress parent, TreeAddress target) {
    if (parent == NULL || target == NULL)
        return;
    if (parent->first == target) {
        parent->first = target->next;
        return;
    }
    TreeAddress curr = parent->first;
    if (curr == NULL)
        return;
    while (curr->next != NULL) {
        if (curr->next == target) {
            curr->next = target->next;
            return;
        }
        curr = curr->next;
    }
}

int CountTree(TreeAddress trAddr) {
    if (trAddr == NULL)
        return 0;
    Comment* cmt = (Comment*)trAddr->info;
    int count = (cmt == NULL || cmt->commentId != 0) ? 1 : 0; // skip dummy commentId 0
    count += CountTree(trAddr->first);
    count += CountTree(trAddr->next);
    return count;
}

void TreeLambda(TreeAddress node, void (*func)(ElType)) {
    if (node == NULL || func == NULL)
        return;

    func(node->info);

    TreeAddress p = node->first;
    while (p != NULL) {
        TreeLambda(p, func);
        p = p->next;
    }
}
