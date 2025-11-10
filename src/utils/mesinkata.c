/* File: mesinkata.h */
/* Definisi Mesin Word: Model Akuisisi Versi I */
#include "../adt/main.h"

boolean EndWord;
boolean InvalidInput;
Word currentWord;
//===== IGNORE 'SPACE' AND READ NEXT CHAR =====
void IgnoreBlanks(){
   while ( currentChar == BLANK){
      ADV();   // if blank (' ') read next char
   }
}

//===== CLEAR WORD =====
void ClearWord(Word* w){
   str_clr(w->TabWord);
   w->Length =0;
}
//===== INITIALIZE COMMAND READING =====
void STARTCMD(){
   InvalidInput = true;
   while (InvalidInput){
      printf("> ");
      START();
      if (currentChar == MARK) EndWord = true;
      else{
         EndWord = false;
         CopyWord("cmd");
      }
   }
}

//===== INITIALIZE LINE READING =====
void STARTLINE(){
   InvalidInput = true;
   while (InvalidInput)
   {
      START();
      if( currentChar == MARK) EndWord = true;
      else {
         EndWord =false;
         CopyWord("line");
      }
   }  
}

//===== INITIALIZE WORD READING =====
void STARTWORD(){
   InvalidInput = true;
   while (InvalidInput){
      START();
      IgnoreBlanks();
      if ( currentChar == MARK){
         EndWord = true;
      }
      else{
         EndWord = false;
         CopyWord("word");
      }
   }
}

//===== READ NEXT WORD =====
void ADVWORD(){
   IgnoreBlanks();
   if( currentChar==MARK){
      EndWord = true;
   }
   else{
      EndWord = false;
      CopyWord("word");
   }
}

//===== COPY STDIN into WORD or LINE or COMMAND' =====
void CopyWord(char type[]){
   int i = 0;
   ClearWord(&currentWord); //clear isi dari currentWord agar tidak overlap
   while ( currentChar != MARK ){
      currentWord.TabWord[i] =  currentChar;
      if(currentChar!='\n') i++;
      ADV();
      
      if (currentChar == BLANK && str_cmp(type,"cmd")){
         printf("[ERROR] : Perintah tidak boleh memuat SPASI\n");
         InvalidInput = true;
         ClearPita(); // clear stdin
         break;
      }
      else if (str_cmp(type,"word") && currentChar == BLANK){
         break;
      }
      else if (currentChar == '\n'){
         printf("[ERROR] : Perintah harus diakhiri ';'\n"); //tidak perlu clear pita karena udh bersih (kalau clear lgi bakal error)
         InvalidInput = true;
         break;
      }
   }
   if(currentChar == MARK) {
      InvalidInput = false;
      EndWord = true; 
   }
   currentWord.Length = i;
}


