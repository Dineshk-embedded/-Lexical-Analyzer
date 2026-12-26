#include "lexer.h"

static const char *typeName(TokenType type)
{
    switch (type)
    {
        case KEYWORD:           return "Keyword";
        case OPERATOR:          return "Operator";
        case SPECIAL_CHARACTER: return "Special Character";
        case CONSTANT:          return "Constant";
        case IDENTIFIER:        return "Identifier";
        case UNKNOWN:           return "Unknown";
        case END_OF_FILE:       return "End of File";
    }
    return "Invalid";
}

int main(int argc, char *argv[]) {
    if (argc != 2){
        printf("Usage: %s <file.c>\n", argv[0]);
        return 1;
    }
    initializeLexer(argv[1]);

    Token token;
    while ((token = getNextToken()).type != END_OF_FILE){
        // printf("Token: %s, Type: %d\n", token.lexeme, token.type);

        printf("TOKEN : %-10s ",token.lexeme);
        printf("TYPE : %s\n",typeName(token.type));
    }

    return 0;
}
