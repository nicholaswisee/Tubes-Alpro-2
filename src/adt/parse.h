#ifndef PARSE_H
#define PARSE_H

extern char loadFolder[30];

char*** ReadFile(char fileName[]);

void LoadFolder();
void LoadFileComment();
void SaveFile(char*** isi, char fileName[]);

void LoadPost();
void LoadVote();

#endif
