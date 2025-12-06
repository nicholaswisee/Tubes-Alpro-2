#include "../adt/main.h"

List comments;
// FOR EACH LIST, MAKE A DUMMY AS HEAD OF THE TREE
int GenerateId() {
    Address cmtAddr = comments.head;
    int id = 0;
    while (cmtAddr != NULL) {
        Tree* tr = (Tree*)cmtAddr->info;
        id += CountTree(tr->root); // set comment ID
        cmtAddr = cmtAddr->next;
    }
    return id;
}
Comment* WriteComment(char postId[], char comId[]) {
    Comment* cmt = malloc(sizeof(Comment));
    if (cmt == NULL)
        return NULL;
    StrCpy(currentWord.tabWord, cmt->contents); // set Comment content
    StrCpy(currentUser.user_id, cmt->authorId); // set author ID
    cmt->parentCommentId = StrToInt(comId);     // set ParentCOmment ID
    StrCpy(postId, cmt->postId);                // set Reply PostID
    cmt->downVotes = 0;                         // Initiate 0
    cmt->upVotes = 0;                           // Initiate 0
    Address addr = getPostAdd(postId);
    if (addr != NULL) {
        cmt->commentId = GenerateId() + 1;
    } else
        cmt->commentId = 1; // initiate comment ID if it was first cmt
    return cmt;
}

Tree* DummyComment(char postId[]) {
    Tree* tr = malloc(sizeof(Tree));
    if (tr == NULL)
        return NULL;
    CreateTree(tr);
    // make dummy data
    Comment* cmt = malloc(sizeof(Comment));
    if (cmt == NULL) {
        free(tr);
        return NULL;
    }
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
        if (tr->root == NULL || tr->root->info == NULL) {
            curr = curr->next;
            continue;
        }
        Comment* cmt = (Comment*)tr->root->info;
        if (StrCmp(postId, cmt->postId)) {
            return curr;
        }
        curr = curr->next;
    }
    // Add Dummy if Found in post database
    if (PostExists(postId)) {
        // Add dummy (add this post address to Comment List)
        InsertLast(&comments, DummyComment(postId));
        // return address yang baru dimasukkan (tail)
        Address tail = comments.head;
        while (tail != NULL && tail->next != NULL) {
            tail = tail->next;
        }
        return tail;
    }
    return NULL;
}

TreeAddress findCommentParentNode(TreeAddress node, int id) {
    if (node == NULL || node->first == NULL)
        return NULL;

    TreeAddress child = node->first;
    while (child != NULL) {
        Comment* cmt = (Comment*)child->info;
        if (cmt->commentId == id) {
            return node;
        }
        TreeAddress result = findCommentParentNode(child, id);
        if (result != NULL)
            return result;

        child = child->next;
    }
    return NULL;
}
TreeAddress getCommentAddr(Address postAddr, int comId) {
    Tree* tr = (Tree*)postAddr->info;
    TreeAddress parent = findCommentParentNode(tr->root, comId);
    if (parent == NULL)
        return NULL;
    TreeAddress child = parent->first;
    while (child != NULL) {
        Comment* cmt = (Comment*)child->info;
        if (cmt->commentId == comId) {
            return child;
        }
        child = child->next;
    }
    return NULL;
}

void PrintComments(TreeAddress postAddr, int indent, int* num) {
    if (postAddr == NULL)
        return;
    Comment* cmt = (Comment*)postAddr->info;

    if (cmt->commentId != 0) { // skip dummy
        for (int i = 0; i < indent; i++)
            printf("  ");
        if (indent != 0)
            printf("└── ");
        if (indent == 1) {
            printf("%d. ", *num);
            (*num)++;
        }
        char* username = FindUsernameById(cmt->authorId);
        if (username == NULL)
            username = "UsernameNotFound";
        printf("[%d] (%s) %s\n", cmt->commentId, username, cmt->contents);

        for (int i = 0; i < indent; i++)
            printf("  ");
        printf("    ↑%d  ↓%d\n", cmt->upVotes, cmt->downVotes);
    }

    TreeAddress child = postAddr->first;
    while (child != NULL) {
        PrintComments(child, indent + 1, num);
        child = child->next;
    }
}

// Tester
void PrintAll() {
    printf("Komentar :\n");
    Address addr = (Address)comments.head;
    int i = 0;
    while (addr != NULL) {
        printf("Komentar Post%d :\n", i);
        Tree* tr = (Tree*)addr->info;
        TreeAddress trAddr = (TreeAddress)tr->root;
        int num = 1;
        PrintComments(trAddr, 0, &num);
        i++;
        addr = addr->next;
    }
}

void ReduceCommentId(TreeAddress trAddr, int comId) {
    if (trAddr == NULL)
        return;
    TreeAddress child = trAddr->first;
    while (child != NULL) {
        ReduceCommentId(child, comId);
        Comment* cmt = (Comment*)child->info;
        if (cmt->commentId > comId)
            cmt->commentId -= 1;
        if (cmt->parentCommentId > comId)
            cmt->parentCommentId--;
        child = child->next;
    }
}
void DeleteSubComment(Tree* tr, TreeAddress node) {
    if (node == NULL)
        return;
    TreeAddress p = node->first;
    while (p != NULL) {
        TreeAddress q = p->next;
        DeleteSubComment(tr, p);
        p = q;
    }
    Comment* cmt = (Comment*)node->info;
    Address currAddr = comments.head;
    while (currAddr != NULL) {
        Tree* currTree = (Tree*)currAddr->info;
        ReduceCommentId(currTree->root, cmt->commentId);
        currAddr = currAddr->next;
    }
    free(node->info);
    free(node);
}

static void RemoveVotesInSubtree(TreeAddress node) {
    if (node == NULL)
        return;
    Comment* cmt = (Comment*)node->info;
    if (cmt != NULL && cmt->commentId != 0) {
        char cid[16];
        sprintf(cid, "%d", cmt->commentId);
        RemoveVotesByTarget("COMMENT", cid);
    }
    TreeAddress child = node->first;
    while (child != NULL) {
        RemoveVotesInSubtree(child);
        child = child->next;
    }
}
void DeleteComment(char postId[], char comId[]) {
    Address postAddr = getPostAdd(postId);
    if (postAddr == NULL) {
        PrintError("[ERROR] : Postingan %s tidak ditemukan.\n", postId);
        return;
    }

    int commentId = StrToInt(comId);
    Tree* tr = (Tree*)postAddr->info;
    TreeAddress parent = findCommentParentNode(tr->root, commentId);
    TreeAddress child = getCommentAddr(postAddr, commentId);

    if (child == NULL || parent == NULL) {
        PrintError("[ERROR] : Komentar #%s tidak ditemukan.\n", comId);
        return;
    }

    // Hapus semua vote terkait subtree komentar yang dihapus
    RemoveVotesInSubtree(child);

    DetachTreeNode(parent, child);
    DeleteSubComment(tr, child);
    PrintSuccess("Komentar #%s beserta balasannya berhasil dihapus.\n", comId);
}

void AddComment(char postId[], char comId[]) {
    Address addr = getPostAdd(postId);
    if (addr == NULL) { // kosong di list of comment, dan juga list of post
        PrintError("[ERROR] : Postingan %s tidak ditemukan.\n", postId);
        return;
    }

    // Check if parent comment exists when comId != -1
    if (StrToInt(comId) != (-1)) {
        TreeAddress trAdd = getCommentAddr(addr, StrToInt(comId));
        if (trAdd == NULL) {
            PrintError("[ERROR] : Komentar #%s tidak ditemukan.\n", comId);
            return;
        }
    }

    printf("Masukkan isi komentar : \n");
    STARTLINE();
    if (StrLen(currentWord.tabWord) >= 1000) {
        PrintError("[ERROR]: Isi komentar terlalu panjang! Maksimal 999 karakter.\n");
        return;
    }
    Comment* currCmt = WriteComment(postId, comId);
    Tree* tr = (Tree*)addr->info;
    if (StrToInt(comId) == (-1)) {
        AddChild(tr->root, NewTreeNode(currCmt));
        printf("Komentar berhasil ditambahkan ke post %s\n", postId);
    } else {
        TreeAddress trAdd = getCommentAddr(addr, StrToInt(comId));
        AddChild(trAdd, NewTreeNode(currCmt));
        printf("Balasan berhasil ditambahkan ke komentar #%s\n", comId);
    }
    // Tree *tr = (Tree*) comments.head->info;
    // TreeAddress trAddr = (TreeAddress) tr->root;
    // printf("Komentar : \n");
    // PrintAll(trAddr, 0);
}

void AddCommentFile(Comment* cmt) {
    Address addr = getPostAdd(cmt->postId);
    if (addr == NULL) {
        PrintError("[ERROR] : Postingan %s tidak ditemukan.\n", cmt->postId);
        return;
    }
    Tree* tr = (Tree*)addr->info;
    if (cmt->parentCommentId == (-1)) {
        AddChild(tr->root, NewTreeNode(cmt));
        // printf("Komentar berhasil ditambahkan ke post %s\n",cmt->postId);
    } else {
        TreeAddress trAdd = getCommentAddr(addr, cmt->parentCommentId);
        if (trAdd == NULL) {
            PrintError("[ERROR] : Komentar parent #%d tidak ditemukan. untuk post %s\n", cmt->parentCommentId,
                       cmt->postId);
            free(cmt); // Free memory karena comment tidak bisa ditambahkan
            return;
        }
        AddChild(trAdd, NewTreeNode(cmt));
        // printf("Balasan berhasil ditambahkan ke komentar #%d\n",cmt->parentCommentId);
    }
}
