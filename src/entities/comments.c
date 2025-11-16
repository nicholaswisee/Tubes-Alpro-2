#include "../adt/main.h"


List comments;
// FOR EACH LIST, MAKE A DUMMY AS HEAD OF THE TREE



Comment* WriteComment(char postId[], char comId[]){
    Comment *cmt = malloc(sizeof(Comment));
    STARTLINE();
    StrCpy(currentWord.tabWord, cmt->contents); // set Comment content
    // TODO : SET AUTHOR ID BASED ON CURR USER ID
    cmt->parentCommentId = StrToInt(comId); // set ParentCOmment ID
    StrCpy(postId,cmt->postId); // set Reply PostID
    cmt->downVotes = 0; // Initiate 0
    cmt->upVotes = 0; // Initiate 0
    Address addr = getPostAdd(postId);
    if (addr != NULL)  {
        Tree* tr = (Tree*) addr->info;
        cmt->commentId =CountTree(tr->root);
    }
    else
        cmt->commentId = 1;
    return cmt;
}

Tree* DummyComment(char postId[]) {
    Tree* tr = malloc(sizeof(Tree));
    CreateTree(tr);
    // make dummy data
    Comment* cmt = malloc(sizeof(Comment));
    cmt->commentId = 0;
    cmt->contents[0] = '\0';
    StrCpy(postId, cmt->postId);
    // make root node
    tr->root = NewTreeNode(cmt);
    return tr;
}
// int findLastCmtID(TreeAddress trAddr ){
//     if (trAddr == NULL) return 0;
//     Comment *cmt = (Comment*) trAddr->info;
//     int val = cmt->commentId;
//     TreeAddress child = trAddr->first;
//     while (child != NULL) {
//         int temp = findLastCmtID(child);
//         if(temp >= val) val = temp;
//         child = child->next;
//     }
//     return val;
// }

// int getLastCmtID(Address postAddr){
//     if (postAddr == NULL) return 0;
//     Tree *tr = (Tree*) postAddr->info;
//     TreeAddress trAddr = (TreeAddress) tr->root;
//     return findLastCmtID(trAddr);
// }

Address getPostAdd(char postId[]) {
    Address curr = comments.head;
    while (curr != NULL) {
        Tree* tr = (Tree*)curr->info;
        Comment* cmt = (Comment*)tr->root->info;
        if (StrCmp(postId, cmt->postId)) {
            return curr;
        }
        curr = curr->next;
    }
    //TODO : FIND POST ID IN POST DATA BASE
    //Add Dummy if Found in data base
    // InsertLast(&comments,DummyComment(postId));
    return NULL;
}

TreeAddress findCommentParentNode(TreeAddress node, int id) {
    if (node == NULL || node->first == NULL ) return NULL;

    TreeAddress child = node->first;
    while (child != NULL) {
        Comment *cmt = (Comment*) child->info;
        if (cmt->commentId == id) {
            return node;   
        }
        TreeAddress result = findCommentParentNode(child, id);
        if (result != NULL) return result;

        child = child->next;
    }
    return NULL;
}
TreeAddress getCommentAddr(Address postAddr, char comId[]){
    Tree *tr = (Tree*) postAddr->info;
    TreeAddress parent = findCommentParentNode(tr->root, StrToInt(comId));
    if(parent == NULL) return NULL;
    TreeAddress child = parent->first;
    while (child != NULL) {
        Comment *cmt = (Comment*) child->info;
        if (cmt->commentId == StrToInt(comId)) {
            return child;
        }
        child = child->next;
    }
    return NULL;  
}


void PrintComments(TreeAddress postAddr, int indent){
    if (postAddr == NULL) return;
    Comment *cmt = (Comment*) postAddr->info;
    
    if(cmt->commentId != 0){ //skip dummy
        for(int i=0; i<indent;i++)
        printf("  ");
        if(indent !=0 ) printf("└── ");
        // printf("(%s) ",cmt->authorId); TODO : jdiin nama author
        printf("%d. %s\n",cmt->commentId,cmt->contents);
        
        for(int i=0; i<indent;i++)
        printf("  ");
        printf("    ↑%d  ↓%d\n",cmt->upVotes,cmt->downVotes);
    }
    
    TreeAddress child = postAddr->first;
    while (child != NULL) {
        PrintComments(child, indent + 1);
        child = child->next;
    }
}

//Tester
void PrintAll(){
    Address addr = (Address) comments.head;
    int i=0;
    while(addr!=NULL){
        printf("Komentar Post%d :\n",i);
        Tree *tr = (Tree*) addr->info;
        TreeAddress trAddr = (TreeAddress) tr->root;
        PrintComments(trAddr,0);
        i++;
        addr = addr->next;
    }
}

void ReduceCommentId(TreeAddress trAddr, int comId){
    if(trAddr == NULL) return;
    TreeAddress child = trAddr->first;
    while (child != NULL) {
        ReduceCommentId(child,comId);
        Comment *cmt = (Comment*) child->info;
        if(cmt->commentId > comId) 
        cmt->commentId-= 1 ;
        child = child->next;
    }
}
void DeleteSubComment(Tree* tr,TreeAddress node){
    if(node == NULL) return;
    TreeAddress p = node->first;
    while(p != NULL){
        TreeAddress q = p->next;
        DeleteSubComment(tr,p);
        p = q;
    }
    Comment* cmt = (Comment*) node->info;
    ReduceCommentId(tr->root,cmt->commentId);
    free(node->info);//TODO : Semua info HARUS malloc (PASTIIN ULANG)
    free(node);
}
void DeleteComment(char postId[], char comId[]){
    Address postAddr = getPostAdd(postId);
    if(postAddr == NULL){
        printf("[ERROR] : Postingan %s tidak ditemukan\n",postId);
        return;
    }
    Tree* tr = (Tree*) postAddr->info;
    TreeAddress parent = findCommentParentNode(tr->root, StrToInt(comId));
    TreeAddress child = getCommentAddr(postAddr,comId);
    if(child == NULL || parent == NULL){
        printf("[ERROR] : Komentar #%s tidak ditemukan\n",comId);
        return;
    }
    DetachTreeNode(parent,child);
    DeleteSubComment(tr,child);
    // PrintAll();
}

void AddComment(char postId[], char comId[]){
    printf("Masukkan isi komentar : \n");
    Comment* currCmt = WriteComment(postId, comId);
    Address addr = getPostAdd(postId);
    if(addr == NULL){
        //UNCOMMENT AFTER POST IMPLEMENTED
        // printf("[ERROR] : Postingan %s tidak ditemukan\n",postId);
        // return; 
        //Add Dummy (delete after implement post)
        InsertLast(&comments,DummyComment(postId));
        addr = getPostAdd(postId);
    }
    Tree *tr = (Tree*) addr->info;
    if(StrToInt(comId)==(-1)){
        AddChild(tr->root, NewTreeNode(currCmt));
        printf("Komentar berhasil ditambahkan ke post %s\n",postId);
    }
    else{
        TreeAddress trAdd = getCommentAddr(addr,comId);
        if (trAdd == NULL){
            printf("[ERROR] : Komentar #%s tidak ditemukan\n",comId);
            return;
        }
        AddChild(trAdd, NewTreeNode(currCmt));
        printf("Balasan berhasil ditambahkan ke komentar #%s\n",comId);
    }   
    // Tree *tr = (Tree*) comments.head->info;
    // TreeAddress trAddr = (TreeAddress) tr->root;
    // printf("Komentar : \n");
    // PrintAll(trAddr, 0); 
}
