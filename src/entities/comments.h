#ifndef COMMENTS_H
#define COMMENTS_H

#include "../adt/main.h"

typedef struct {
    char postId[20]; // Key
    int commentId;   // reset for every post id
    char authorId[20];
    int parentCommentId;
    char contents[1000];
    int upVotes;
    int downVotes;
} Comment;

extern List comments;

//===== Get the Last Index Value on a Post =====
int findLastCmtID (TreeAddress trAddr);
int getLastCmtID (Address Addr);

//===== Get Post Adress in Comments List =====
Address getPostAdd (char postId[]);

//===== Recursively find the address of Comment node ======
TreeAddress findCommentNode (TreeAddress node, int id);

//====== get the address of CommentNode for a specific post ======
TreeAddress getCommentAddr (Address addr, char comId[]);

//===== Write Comments function =====
Comment* WriteComment (char postId[], char comId[]);

//===== Dummy Comments as Root =====
Tree* DummyComment (char postId[]);

//===== Add Comment to list ======
void AddComment (char postId[], char comId[]);

//===== Print Comments on a post =====
void PrintComments (TreeAddress node, int indent);

//===== Main function of Comments =====
void MainComments (char postId[], char comId[]);

#endif
