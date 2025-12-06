#ifndef TRENDING_H
#define TRENDING_H

// Get past time in DD/MM/YYYY HH:MM:SS format
char* GetPastTime(const char duration[], const char unit[]);

// Validae unit
boolean IsTimeValid(const char duration[], const char unit[]);

// Add word to frequency list
void AddToList(char wordList[][50], int freq[], char word[]);

// update sentence to list
void FreqAnalyzer(char sentence[], char wordList[][50], int freq[]);

// rekursi setiap comment yg ad di node Post
void CommentFreqAnalyzer(TreeAddress node, char wordList[][50], int freq[]);

// sort frequency list
void SortFrequency(char wordList[][50], int freq[]);

// Show trending
void ShowTrending(const char subgName[], const char duration[], const char unit[]);

#endif
