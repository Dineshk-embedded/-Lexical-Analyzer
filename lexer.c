#include "lexer.h"
static FILE *source = NULL;
static int line_number = 1;

void initializeLexer(const char* filename)
{
    if (filename == NULL)
    {
        fprintf(stderr, "Usage: ./lexer <file.c>\n");
        return;
    }

    const char *ext = strrchr(filename, '.');
    if (ext == NULL || strcmp(ext, ".c") != 0)
    {
        fprintf(stderr, "Error: %s is not a .c file\n", filename);
        return;
    }

    source = fopen(filename, "r");
    if (source == NULL)
    {
        perror(filename);
        return;
    }

    line_number = 1;
}

static void addChar(Token *token, int *len, int ch)
{
    if (*len < MAX_TOKEN_SIZE - 1)
        token->lexeme[(*len)++] = ch;
}

Token getNextToken(void)
{
    Token token = {"", UNKNOWN};
    int len = 0;
    int ch, next;

    if (source == NULL)
    {
        token.type = END_OF_FILE;
        return token;
    }

    /* Skip whitespace, comments and # lines */
    while ((ch = fgetc(source)) != EOF)
    {
        if (ch == '\n')
            line_number++;                                                // NEXT LINE
        else if (isspace(ch))
            continue;                                                     // SPACE
        else if (ch == '#')
        {
            while ((ch = fgetc(source)) != EOF && ch != '\n')
                ;
            ungetc(ch, source);
        }
        else if (ch == '/')
        {
            next = fgetc(source);
            if (next == '/')
            {
                while ((ch = fgetc(source)) != EOF && ch != '\n')
                    ;
                ungetc(ch, source);
            }
            else if (next == '*')
            {
                int prev = 0;
                while ((ch = fgetc(source)) != EOF && !(prev == '*' && ch == '/'))
                {
                    if (ch == '\n')
                        line_number++;
                    prev = ch;
                }
                if (ch == EOF)
                {
                    strcpy(token.lexeme, "/*");
                    return token;   /* unterminated comment */
                }
            }
            else
            {
                ungetc(next, source);
                break;              /* '/' is an operator */
            }
        }
        else
            break;
    }

    if (ch == EOF)
    {
        fclose(source);
        source = NULL;
        token.type = END_OF_FILE;
        return token;
    }

    addChar(&token, &len, ch);

    if (isalpha(ch) || ch == '_')
    {
        while ((ch = fgetc(source)) != EOF && (isalnum(ch) || ch == '_'))
            addChar(&token, &len, ch);
        ungetc(ch, source);
    }
    else if (isdigit(ch))
    {
        while ((ch = fgetc(source)) != EOF && (isalnum(ch) || ch == '.'))
            addChar(&token, &len, ch);
        ungetc(ch, source);
    }
    else if (ch == '"' || ch == '\'')
    {
        int quote = ch;

        while ((ch = fgetc(source)) != EOF && ch != '\n')
        {
            addChar(&token, &len, ch);
            if (ch == quote)
                break;
            if (ch == '\\' && (next = fgetc(source)) != EOF)
                addChar(&token, &len, next);
        }
        if (ch != quote)
        {
            if (ch == '\n')
                ungetc(ch, source);
            return token;           /* unterminated literal */
        }
    }
    else if (ch != '\0' && strchr(operators, ch) != NULL)
    {
        static const char *pairs[] = {
            "==", "!=", "<=", ">=", "+=", "-=", "*=", "/=", "%=", "&=",
            "|=", "^=", "++", "--", "&&", "||", "<<", ">>", "->"
        };

        next = fgetc(source);
        for (size_t i = 0; i < sizeof(pairs) / sizeof(pairs[0]); i++)
        {
            if (ch == pairs[i][0] && next == pairs[i][1])
            {
                addChar(&token, &len, next);
                break;
            }
        }

        if (len == 1)
            ungetc(next, source);
        else if (strcmp(token.lexeme, "<<") == 0 || strcmp(token.lexeme, ">>") == 0)
        {
            next = fgetc(source);
            if (next == '=')
                addChar(&token, &len, next);
            else
                ungetc(next, source);
        }
    }

    categorizeToken(&token);
    return token;
}