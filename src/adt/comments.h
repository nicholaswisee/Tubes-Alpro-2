#ifndef COMMENTS_H
#define COMMENTS_H

typedef struct 
{
    char postId[20]; //Key 
    int commentId; //reset for every post id
    char authorId[20];
    int parentCommentId;
    char contents[1000];
    int upVotes;
    int downVotes;    
} Comment;

extern List comments;

//===== Write Comments function =====
Comment WriteComment(char postId[], char comId[]);


//===== Main function of Comments =====
void MainComments(char postId[], char comId[]);

#endif