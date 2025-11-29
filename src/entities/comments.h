#ifndef COMMENTS_H
#define COMMENTS_H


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

//===== Get Post Adress in Comments List =====
Address getPostAdd(char postId[]);

//===== Recursively find the address of Parent Comment node ======
TreeAddress findCommentParentNode(TreeAddress node, int id);
//====== get the address of CommentNode for a specific post ======
TreeAddress getCommentAddr(Address addr, int comId);

//===== Write Comments function =====
Comment* WriteComment(char postId[], char comId[]);

//===== Dummy Comments as Root =====
Tree* DummyComment(char postId[]);


//===== Delete Comments =====
void ReduceCommentId(TreeAddress trAddr, int comId);
void DeleteSubComment(Tree* tr,TreeAddress node);
void DeleteComment(char postId[], char comId[]);

//===== Print Comments on a post =====
void PrintComments(TreeAddress node, int indent, int* num);

void PrintAll();
//===== Add Comment to list ======
void AddComment(char postId[], char comId[]);

//===== Add Comment to list from file
void AddCommentFile(Comment* cmt);
#endif
