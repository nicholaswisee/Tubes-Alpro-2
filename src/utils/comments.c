#include "../adt/main.h"

List comments;
//FOR EACH LIST, MAKE A DUMMY AS HEAD OF THE TREE



Comment* WriteComment(char postId[], char comId[]){
    Comment *cmt = malloc(sizeof(Comment));
    printf("Masukkan isi komentar : \n");
    STARTLINE();
    printf("Komentar berhasil ditambahkan ke post XXX\n");
    StrCpy(currentWord.tabWord,cmt->contents); // set Comment content
    //TODO : SET AUTHOR ID BASED ON CURR USER ID
    cmt->parentCommentId = StrToInt(comId); // set ParentCOmment ID
    StrCpy(postId,cmt->postId); // set Reply PostID
    cmt->downVotes = 0; // Initiate 0
    cmt->upVotes = 0; // Initiate 0
    // cmt->
    return cmt;
}

Tree* DummyComment(char postId[]){
    Tree *tr = malloc(sizeof(Tree));
    CreateTree(tr);
    //make dummy data
    Comment *cmt = malloc(sizeof(Comment));
    cmt->commentId =0;
    StrCpy(postId,cmt->postId);
    //make root node
    tr->root = NewTreeNode(cmt);
    return tr;
}

Address getPostAdd(char postId[]){
    Address curr = comments.head;
    while(curr != NULL){
        Tree *tr = (Tree*) curr->info;
        Comment *cmt = (Comment*) tr->root->info;
        if(StrCmp(postId,cmt->postId)){
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}
TreeAddress findCommentNode(TreeAddress node, int id) {
    if (node == NULL) return NULL;

    Comment *cmt = (Comment*) node->info;
    if (cmt->commentId == id) {
        return node;
    }

    TreeAddress child = node->first;
    while (child != NULL) {
        TreeAddress result = findCommentNode(child, id);
        if (result != NULL) return result;
        child = child->next;
    }

    return NULL;
}
TreeAddress getCommentAddr(char postId[], char comId[]){
    Address addr = getPostAdd(postId);
    if (addr == NULL) return NULL;

    Tree *tr = (Tree*) addr->info;
    return findCommentNode(tr->root, StrToInt(comId));  // skip dummy
}

void AddComment(char postId[], char comId[]){
    Comment* currCmt = WriteComment(postId, comId);
    Address addr = getPostAdd(postId);
    if(addr == NULL){
        //Add Dummy
        InsertLast(&comments,DummyComment(postId));
        addr = getPostAdd(postId);
    }
    Tree *tr = (Tree*) addr->info;
    if(StrToInt(comId)==(-1)){
        AddChild(tr->root, NewTreeNode(currCmt));
    }
    else{

    }
}
void MainComments(char postId[], char comId[]){

}