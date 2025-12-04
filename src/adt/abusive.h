#ifndef ABUSIVE_H
#define ABUSIVE_H

#define MAX_ABUSIVE 300

extern char abusiveList[MAX_ABUSIVE][50];

void LoadAbusive();
void PrintAbusive();
boolean CheckAbuse(const char str[]);
#endif
