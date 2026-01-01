#ifndef LEXER_H
#define LEXER_H

#define MAX_KEYWORDS 100

FILE* open_file(int argc,char* argv[]);      //function to open input file
void initializeLexer(FILE* fptr);            //function to start the lexical analysier 
void getNextToken();                         //function to get tokens and categorize them

int isKeyword(const char* str);          //sub-function to check token is keyword or not
int isOperator(char ch );                //sub-function to check token is operator or not
int isSpecialCharacter(char ch);         //sub-function to check token is special charcter or not
int isConstant(char ch);                 //sub-function to check token is constant or not
int isIdentifier(const char* str);       //sub-function to check token is identifier or not
int check_delimiter(char ch);            //sub-function to check token is delimiter or not
int checkBrackets(char *expr);           //function to check if all brackets are balenced or not

#endif
