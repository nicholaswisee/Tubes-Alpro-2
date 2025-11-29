#ifndef PARSE_H
#define PARSE_H

extern char loadFolder[30];

char*** ReadFile(char fileName[]);

void LoadFolder();
//===== Load Comments dari File =====
void LoadFileComment();

void SaveFile(char*** isi, char fileName[]);

void LoadPost();
void SavePost();
void LoadVote();
void SaveVote();
void LoadSubgroddit();
void SaveSubgroddit();

//===== Save Comments to Char[][][] =====
void SaveFileComment();
//===== Save All File =====
void SaveAll();
#endif
