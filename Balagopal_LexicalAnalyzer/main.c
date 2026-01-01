/*
NAME: BALAGOPAL R NAYAK
DESCRIPTION: Lexical Analyzer is a program which converts the stream of individual characters, normally arranged as lines into the stream of lexical tokens. Tokenization for instance of words and punctuation symbols that make up source code. The main purpose/goal of the project is to take in a C file and produce the sequence of tokens that can be used for the next stage in compilation. This should also take care of necessary error handling conditions that may occur during tokenization.
PRE-REQUISITE:  File I/O operations
                File pointers
                String operations
*/

//including necessary libraries
#include <stdio.h>
#include "header_lexical.h"

int main(int argc, char *argv[])          //main starts here   
{
    if(argc < 2)               //if input arguments not passed properly
    {
        printf("ERROR: \n       Input: ./a.out <input file>\n");      //print error message and exit the program
        return 0;            
    }
    FILE* fptr = open_file(argc,argv);         //function call to open the input file
    initializeLexer(fptr);                     //function to start lexical analysier
    getNextToken();                            //function to get tokens and categorize them accordingly

    return 0;
}
