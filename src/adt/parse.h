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

void LoadPost();
void SavePost();
void LoadVote();
void SaveVote();

//===== Save All File =====
void SaveAll();
//===== Load All File =====
void LoadAll();
#endif
