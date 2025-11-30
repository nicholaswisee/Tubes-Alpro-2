#ifndef PARSE_H
#define PARSE_H

extern char loadFolder[30];

char*** ReadFile(char fileName[]);

void LoadFolder();

void LoadUser();

//===== Load Comments dari File =====
void LoadComment();
//===== Save Comments to Char[][][] =====
void SaveComment();

void SaveFile(char*** isi, char fileName[]);

void LoadSocial();
void SaveSocial();
void LoadPost();
void SavePost();
void LoadVote();
void SaveVote();
void LoadSubgroddit();
void SaveSubgroddit();

//===== Save All File =====
void SaveAll();
//===== Load All File =====
void LoadAll();
#endif
