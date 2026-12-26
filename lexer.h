#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>
#include <stdlib.h>  
#include <string.h>
#include <ctype.h>
#define MAX_KEYWORDS 32
#define MAX_TOKEN_SIZE 100

typedef enum {
    KEYWORD,
    OPERATOR,
    SPECIAL_CHARACTER,
    CONSTANT,
    IDENTIFIER,
    UNKNOWN,
    END_OF_FILE
} TokenType;

typedef struct {
    char lexeme[MAX_TOKEN_SIZE];
    TokenType type;
} Token;

// //FILE 
// static FILE *source = NULL;
// static int line_number = 1;

// //TOKENS
// static const char* keywords[MAX_KEYWORDS] = {
//     "int", "float", "return", "if", "else", "while", "for", "do", "break", "continue",
//     "char", "double", "void", "switch", "case", "default", "const", "static", "sizeof", "struct"
// };

// static const char* operators = "+-*/%=!<>|&";
// static const char* specialCharacters = ",;{}()[]";
extern const char* operators;

void initializeLexer(const char* filename);
Token getNextToken();
void categorizeToken(Token* token);
int isKeyword(const char* str);
int isOperator(const char* str);
int isSpecialCharacter(char ch);
int isConstant(const char* str);
int isIdentifier(const char* str);

#endif
