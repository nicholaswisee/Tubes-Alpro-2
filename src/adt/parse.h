#ifndef PARSE_H
#define PARSE_H

extern char loadFolder[30];
char*** ReadFile(char fileName[]);

void LoadFolder();

void SaveUser(char mode[], boolean doHash);
void LoadUser();

//===== Load Comments dari File =====
void LoadComment();
//===== Save Comments to Char[][][] =====
void SaveComment(char mode[]);

void SaveFile(char*** isi, char fileName[], char mode[]);

void LoadSocial();
void SaveSocial(char mode[]);
void LoadPost();
void SavePost(char mode[]);
void LoadVote();
void SaveVote(char mode[]);
void LoadSubgroddit();
void SaveSubgroddit(char mode[]);

//===== Save All File =====
void SaveAll();
//===== Load All File =====
void LoadAll();
#endif
