// including necessary libraries
#include <stdio.h>          // standard input-output functions
#include <stdlib.h>         // memory allocation and exit()
#include <string.h>         // string handling functions
#include <ctype.h>          // character classification functions
#include "header_lexical.h"          // user-defined lexical header file

static const char* keywords[MAX_KEYWORDS] = {   // list of C language keywords
    "int", "float", "return", "if", "else", "while", "for", "do", "break", "continue",
    "char", "double", "void", "switch", "case", "default", "const", "static", "sizeof", "struct"
};

static const char* operators = "+-*/%=!<>|&";    // valid operator characters
static const char* specialCharacters = ",;{}()[]:"; // special symbols
const char* delimiters = " \t\n;:(){}[],=+-*/%<>!&|"; // token delimiters

FILE* open_file(int argc, char* argv[])          // function to open input file
{
    FILE* fptr = fopen(argv[1], "r");            // open file in read mode
    if (fptr == NULL)                            // check if file opening failed
    {
        perror("ERROR: File opening failed");    // print error message
        exit(0);                                 // terminate program
    }
    return fptr;                                 // return file pointer
}

int check_delimiter(char ch)                     // checks if character is delimiter
{
    return (strchr(delimiters, ch) != NULL);     // returns true if found
}

void initializeLexer(FILE* fptr)                 // prepares buffer file for tokens
{
    FILE* buffer = fopen("buffer.txt", "w");     // open buffer file for writing
    if (buffer == NULL)                          // check buffer file open error
    {
        printf("ERROR: Buffer file not opened successfully\n"); // error message
        return;                                  // exit function
    }

    printf("Buffer file opened successfully\n"); // confirmation message

    char str[500];                               // temporary token storage
    int index = 0;                               // index for str array
    char ch;                                     // character read from file
    int flag_litteral = 0;                       // flag for string literal detection

    while ((ch = fgetc(fptr)) != EOF)            // read file character by character
    {
        if (ch == '#')                           // handle preprocessor directives
        {
            fprintf(buffer, "%c", ch);           // write '#' to buffer
            while ((ch = fgetc(fptr)) != '\n' && ch != EOF) // read till end of line
            {
                fprintf(buffer, "%c", ch);       // write directive content
            }
            fprintf(buffer, "\n");               // new line after directive
            continue;                            // move to next iteration
        }

        if (ch == '/')                           // check for comments
        {
            int next = fgetc(fptr);              // read next character
            if (next == '/')                     // single-line comment
            {
                while ((ch = fgetc(fptr)) != '\n' && ch != EOF); // skip comment
                continue;
            }
            else if (next == '*')                // multi-line comment
            {
                char prev = 0;                   // store previous character
                while ((ch = fgetc(fptr)) != EOF) // read till comment ends
                {
                    if (prev == '*' && ch == '/') // detect end of comment
                        break;
                    prev = ch;                   // update previous character
                }
                if (ch == EOF)                   // unterminated comment
                    printf("COMPILER ERROR: Unterminated comment block\n");
                continue;
            }
            else
            {
                ungetc(next, fptr);              // put back character if not comment
            }
        }

        if (ch == '"' || flag_litteral)          // handle string literals
        {
            str[index++] = ch;                   // add character to literal

            if (ch == '"' && flag_litteral == 0) // starting quote
            {
                flag_litteral = 1;               // enable literal mode
                continue;
            }

            if (ch == '"' && flag_litteral == 1) // ending quote
            {
                str[index] = '\0';               // terminate string
                fprintf(buffer, "%s\n", str);    // write literal to buffer
                index = 0;                       // reset index
                flag_litteral = 0;               // reset literal flag
                continue;
            }
            continue;
        }

        if (check_delimiter(ch))                 // if delimiter encountered
        {
            if (index > 0)                       // if token exists
            {
                str[index] = '\0';               // terminate token
                fprintf(buffer, "%s\n", str);    // write token to buffer
                index = 0;                       // reset index
            }

            if (ch != ' ' && ch != '\t')         // ignore whitespace
            {
                char next_ch = fgetc(fptr);      // read next character
                if (
                    (ch == '=' && next_ch == '=') ||
                    (ch == '!' && next_ch == '=') ||
                    (ch == '&' && next_ch == '&') ||
                    (ch == '|' && next_ch == '|') ||
                    (ch == '<' && next_ch == '=') ||
                    (ch == '>' && next_ch == '=') ||
                    (ch == '+' && next_ch == '+')
                )
                {
                    fprintf(buffer, "%c%c\n", ch, next_ch); // write multi-char operator
                }
                else
                {
                    fprintf(buffer, "%c\n", ch); // write single character
                    if (next_ch != EOF)
                        ungetc(next_ch, fptr);   // push back unused character
                }
            }
        }
        else
        {
            str[index++] = ch;                   // accumulate characters into token
        }
    }
    fclose(buffer);                              // close buffer file
}
void getNextToken()                           // function to read tokens from buffer and classify them
{
    FILE* buffer = fopen("buffer.txt","r");  // open buffer file in read mode
    printf("Getting tokens now\n");           // print status message
    char temp[200];                           // array to store each token read
    char litteral[200];                       // array to store string literals
    char special[100] = "";                   // array to store brackets for balance checking
    //special[0]='\0';                        // optional manualouti initialization
    int flag=0;                               // flag to track multi-word string literals
    int flag_equals = 0;                      // flag to detect missing expression after '='
    int flag_preprodir = 0;                   // flag to track preprocessor directives
    char preprodir[100];                      // array to store preprocessor directive

    while(fscanf(buffer,"%s",temp)==1)        // read tokens from buffer file one by one
    {
        char d = '"';                         // character used to detect string literal end

        if(flag == 1)                         // if currently inside a string literal
        {            
            if(strchr(temp,d) == NULL)        // if ending quote not found in current token
            {
                strcat(litteral," ");         // add space to literal
                strcat(litteral,temp);        // append current token
                continue;                     // move to next token
            }
            else                              // if ending quote found
            {
                flag = 0;                     // reset literal flag
                strcat(litteral," ");         // add space
                strcat(litteral,temp);        // append final part of literal
                printf("[LITERAL]: %s\n",litteral); // print complete literal
                continue;                     // move to next token
            }
        }

        if(flag_preprodir == 1)                // if inside preprocessor directive
        {
            if(temp[0] == '#')                 // if another directive starts
            {
                printf("[PRE-PROCESSOR DIRECTIVE]: %s\n",preprodir); // print previous directive
                strcpy(preprodir,temp);        // start new directive
                continue;                      // move to next token
            }

            if(isKeyword(temp))                // if keyword encountered after directive
            {
                strcat(preprodir," ");         // add space
                flag_preprodir = 0;            // reset directive flag
                printf("[PRE-PROCESSOR DIRECTIVE]: %s\n",preprodir); // print directive
                printf("[KEYWORD]: %s\n",temp); // print keyword
                continue;                      // move to next token
            }

            strcat(preprodir," ");             // add space
            strcat(preprodir,temp);            // append token to directive
            continue;                          // continue reading directive
        }
    
        if(strlen(temp) != 1 )                 // if token length is more than one character
        {
            int i=0;                           // index variable

            if(temp[i] == '#')                 // if token starts with '#'
            {
                flag_preprodir = 1;            // enable preprocessor flag
                strcpy(preprodir,temp);        // copy token to directive buffer
                continue;                      // move to next token
            }
            
            if(isKeyword(temp))                // check if token is a keyword
            {
                printf("[KEYWORD]: %s\n",temp); // print keyword
                continue;   
            }
            else if ((temp[i] == '=' && temp[i+1] == '=') || 
                     (temp[i] == '!' && temp[i+1] == '=') || 
                     (temp[i] == '&' && temp[i+1] == '&') || 
                     (temp[i] == '|' && temp[i+1] == '|') || 
                     (temp[i] == '<' && temp[i+1] == '=') ||
                     (temp[i] == '>' && temp[i+1] == '=') ||
                     (temp[i] == '+' && temp[i+1] == '+'))
            {
                printf("[OPERATOR]: %s\n",temp); // print multi-character operator
                continue;
            }

            else if(temp[i]=='\'')              // check for character constant
            {
                if(temp[i+2]=='\'')             // valid single character constant
                {
                    goto label_char;            // jump to character handling logic
                }
                else                            // invalid character constant
                {
                    printf("[IDENTIFIER]: %s\n",temp); // treat as identifier
                    printf("COMPILER ERROR: missing terminating ' character\nOnly one character expected between ' '\n");
                }
            }

            else if(temp[i]=='"')               // check for string literal start
            {
                if(temp[strlen(temp)-1] == '"') // if literal ends in same token
                {
                    printf("[LITERAL]: %s\n",temp); // print literal
                    continue;
                }
                flag=1;                         // enable literal continuation flag
                strcpy(litteral,temp);          // copy starting part of literal
                continue;
            }

            else if(temp[0]=='0' && (temp[1]=='x' || temp[1] == 'X')) // hexadecimal constant
            {
                int i=2;                        // start checking after 0x
                while(temp[i])                  // loop through remaining characters
                {
                    if((temp[i]>=65 && temp[i]<=70) || (temp[i]>=97 && temp[i]<=102))
                        i++;                    // valid hex digit
                    else
                    {
                        printf("COMPILER ERROR: invalid decleration of integer constant'%s'\n",temp);
                        continue;
                    }
                }
                if(temp[i]=='\0')               // valid hexadecimal constant
                {
                    printf("[HEXA-CONSTANT]: %s\n",temp);
                    flag_equals=0;
                    continue;
                }
            }

            else if(temp[0]=='0' && (temp[1]=='b' || temp[1] == 'B')) // binary constant
            {
                int i=2;                        // start after 0b
                while(temp[i])                  // loop through digits
                {
                    if((temp[i] == '0') || (temp[i] == '1'))
                        i++;                    // valid binary digit
                    else
                    {
                        printf("COMPILER ERROR: invalid decleration of integer constant'%s'\n",temp);
                        continue;
                    }
                }
                if(temp[i]=='\0')               // valid binary constant
                {
                    printf("[BINARY-CONSTANT]: %s\n",temp);
                    flag_equals=0;
                    continue;
                }
            }

            else if(temp[0]=='0')                // octal constant
            {
                int i=1;                        // start after leading zero
                while(temp[i])                  // check remaining digits
                {
                    if((temp[i]>=48 && temp[i]<=55))
                        i++;                    // valid octal digit
                    else
                    {
                        printf("COMPILER ERROR: invalid decleration of octal contant '%s'\n",temp);
                        continue;
                    }
                }
                if(temp[i]=='\0')               // valid octal constant
                {
                    printf("[OCTAL-CONSTANT]: %s\n",temp);
                    flag_equals=0;
                    continue;
                }
            }
            
            else
            {
label_char:     if(!isdigit(temp[i]))           // if token does not start with digit
                {
                    printf("[IDENTIFIER]: %s\n",temp); // classify as identifier
                    flag_equals=0;
                    continue;        
                }
                else                            // numeric constant handling
                {
                    int i = 0;                  // index variable
                    int dot_count = 0;          // count decimal points
                    int valid = 1;              // validity flag

                    while (temp[i])             // loop through token characters
                    {
                        if (isdigit(temp[i]))   // digit found
                        {
                            i++;
                            continue;
                        }
                        else if (temp[i] == '.') // decimal point found
                        {
                            dot_count++;        // increment dot count
                            if (dot_count > 1)  // more than one dot is invalid
                            { 
                                valid = 0; 
                                break; 
                            }
                        }
                        else                    // invalid character in number
                        {
                            valid = 0;
                            break;
                        }
                        i++;
                    }

                    if (valid)                  // if numeric constant is valid
                    {
                        if (dot_count == 1)
                            printf("[FLOAT-CONSTANT]: %s\n", temp); // floating point constant
                        else
                            printf("[NUMERIC-CONSTANT]: %s\n", temp); // integer constant
                        flag_equals=0;
                    } 
                    else 
                    {
                        printf("COMPILER ERROR: invalid numeric constant '%s'\n", temp); // error message
                    }
                    continue;
                }
            }
        }

        else
{

    if(flag_equals != 0)                          // check if '=' was previously encountered
    {
        if(temp[0] == ';' || temp[0] == ',')      // check for invalid token after '='
        {
            printf("[SPECIAL CHARACTER]: %c\n",temp[0]); // print special character
            printf("COMPILER ERROR : expected expression before '%c' token\n",temp[0]); // error message
            flag_equals=0;                         // reset equals flag
            continue;                              // move to next token
        }
        else
        {
            flag_equals=0;                         // reset equals flag
            continue;                              // continue processing
        }
    }

    int i=0;                                      // index for single character token
    if(isOperator(temp[i]))                       // check if character is an operator
    {
        printf("[Operator]: %c\n",temp[i]);       // print operator
        if(temp[i] == '=')                        // if assignment operator
        {
            flag_equals++;                        // increment equals flag
        }
        continue;                                 // move to next token
    }
    else if(isSpecialCharacter(temp[i]))          // check for special character
    {
        printf("[SPECIAL CHARACTER]: %c\n",temp[i]); // print special character
        if((temp[i]=='(') || (temp[i]== ')') || (temp[i] == '{') || (temp[i]=='}')) // check for brackets
        {
            strcat(special,temp);                 // store bracket for balance checking
        }
        continue;                                 // move to next token
    }
    else if(isalpha(temp[i]))                     // check if alphabetic character
    {
        printf("[IDENTIFIER]: %c\n",temp[i]);     // print identifier
        continue;                                 // move to next token
    }
    else if(isdigit(temp[i]))                     // check if digit
    {
        printf("[CONSTANT]: %c\n",temp[i]);       // print constant
        continue;                                 // move to next token
    }
    else
    {
        printf("[UNKNOWN] : %c\n",temp[i]);       // print unknown token
        continue;                                 // move to next token
    }
}
}
if (!checkBrackets(special))                       // check if brackets are balanced
    printf("COMPILER ERROR:Brackets are NOT balanced\n"); // print error if unbalanced
}

int isKeyword(const char* str)                     // function to check if string is a keyword
{
    int i=0;                                      // index variable
    while(keywords[i])                            // iterate through keyword list
    {
        if(strcmp(str,keywords[i]) == 0)          // compare input with keyword
        {
            return 1;                             // return true if keyword found
        }
        i++;                                      // move to next keyword
    }
    if(i==MAX_KEYWORDS)                           // if end of keyword list reached
    {
        return 0;                                 // return false
    }
}

int isOperator(char ch)                           // function to check if character is operator
{
    if(strchr(operators,ch)!=NULL)                // check if character exists in operators list
    {
        return 1;                                 // return true
    }
    else{
        return 0;                                 // return false
    }
}

int isSpecialCharacter(char ch)                   // function to check special characters
{
    if(strchr(specialCharacters,ch)!=NULL)        // check if character exists in special characters list
    {
        return 1;                                 // return true
    }
    else{
        return 0;                                 // return false
    }
}

int isConstant(char ch)                           // function to check numeric constant
{
    if(isdigit(ch) != 0)                          // check if digit
    {
        return 1;                                 // return true
    }
    else{
        return 0;                                 // return false
    }
}

int checkBrackets(char *expr)                     // function to check balanced brackets
{
    char stack[100];                              // stack to store opening brackets
    int top = -1;                                 // stack top initialization

    for (int i = 0; i < strlen(expr); i++)        // iterate through bracket sequence
    {
        char c = expr[i];                         // current character
        if (c == '(' || c == '{' || c == '[')     // if opening bracket
        {
            stack[++top] = c;                     // push onto stack
        }
        else if (c == ')' || c == '}' || c == ']') // if closing bracket
        {
            if (top == -1)                        // if no matching opening bracket
            { 
                return 0;                         // brackets not balanced
            }
            char last = stack[top--];             // pop last opening bracket
            if ((c == ')' && last != '(') ||
                (c == '}' && last != '{') ||
                (c == ']' && last != '['))        // check bracket mismatch
            {
                return 0;                         // return false on mismatch
            }
        }
    }
    return top == -1;                             // return true if stack is empty
}