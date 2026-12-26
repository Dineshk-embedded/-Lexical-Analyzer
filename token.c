#include "lexer.h"
static const char* keywords[MAX_KEYWORDS] = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if",
    "int", "long", "register", "return", "short", "signed", "sizeof", "static",
    "struct", "switch", "typedef", "union", "unsigned", "void", "volatile", "while"
};
const char* operators = "+-*/%=!<>|&^~?";
static const char* specialCharacters = ",;{}()[].:";

void categorizeToken(Token* token)
{
    if (token == NULL)
        return;

    if (isKeyword(token->lexeme))
        token->type = KEYWORD;
    else if (isIdentifier(token->lexeme))
        token->type = IDENTIFIER;
    else if (isConstant(token->lexeme))
        token->type = CONSTANT;
    else if (strlen(token->lexeme) == 1 && isSpecialCharacter(token->lexeme[0]))
        token->type = SPECIAL_CHARACTER;
    else if (isOperator(token->lexeme))
        token->type = OPERATOR;
    else
        token->type = UNKNOWN;
}

int isKeyword(const char* str)
{
    for (int i = 0; i < MAX_KEYWORDS; i++)
    {
        if (strcmp(str, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

int isOperator(const char* str)
{
    static const char *multi[] = {
        "==", "!=", "<=", ">=", "+=", "-=", "*=", "/=", "%=", "&=", "|=",
        "^=", "++", "--", "&&", "||", "<<", ">>", "->", "<<=", ">>="
    };

    if (str[0] == '\0')
        return 0;
    if (str[1] == '\0')
        return strchr(operators, str[0]) != NULL;

    for (size_t i = 0; i < sizeof(multi) / sizeof(multi[0]); i++)
    {
        if (strcmp(str, multi[i]) == 0)
            return 1;
    }
    return 0;
}

int isSpecialCharacter(char ch)
{
    return ch != '\0' && strchr(specialCharacters, ch) != NULL;
}

int isConstant(const char* str)
{
    size_t len = strlen(str);
    size_t i;
    int dots = 0;

    if (str[0] == '"' || str[0] == '\'')
    {
        if (len < 2 || str[len - 1] != str[0])
            return 0;
        return !(str[0] == '\'' && len == 2);
    }

    if (!isdigit((unsigned char)str[0]))
        return 0;

    if (str[0] == '0' && (str[1] == 'x' || str[1] == 'X'))
    {
        for (i = 2; i < len; i++)
        {
            if (!isxdigit((unsigned char)str[i]))
                return 0;
        }
        return len > 2;
    }

    for (i = 0; i < len; i++)
    {
        if (str[i] == '.')
            dots++;
        else if (!isdigit((unsigned char)str[i]))
            return 0;
    }

    if (dots == 0 && str[0] == '0')
    {
        for (i = 1; i < len; i++)
        {
            if (str[i] > '7')
                return 0;
        }
    }
    return dots <= 1;
}

int isIdentifier(const char* str)
{
    if (!isalpha((unsigned char)str[0]) && str[0] != '_')
        return 0;

    for (size_t i = 1; str[i] != '\0'; i++)
    {
        if (!isalnum((unsigned char)str[i]) && str[i] != '_')
            return 0;
    }
    return 1;
}