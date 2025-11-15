#ifndef TREE_H
#define TREE_H

#include "boolean.h"

typedef void* ElType;

typedef struct TreeNode* TreeAddress;
typedef struct TreeNode {
    ElType info;
    TreeAddress first;
    TreeAddress next;
} TreeNode;

typedef struct {
    TreeAddress root;
} Tree;

TreeAddress NewTreeNode(ElType value);

void CreateTree(Tree *T);

void AddChild(TreeAddress parent, TreeAddress child);

void DeleteSubtree(TreeAddress node);

boolean IsTreeEmpty(Tree T);

void DetachTreeNode(TreeAddress parent, TreeAddress target);

int CountTree(TreeAddress trAddr);

void TreeLambda(TreeAddress node, void (*func)(ElType));

#endif
