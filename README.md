# Lexical Analyzer in C

A hand-written lexer that reads a C source file and splits it into tokens, without using Lex or Flex.

## Features

- Recognises keywords, identifiers, operators, special characters and constants
- Handles multi-character operators such as `==`, `->` and `<<=`
- Handles string and character literals, including escape sequences
- Skips whitespace, comments and preprocessor lines
- Marks invalid tokens such as `09` and `12abc` as `Unknown`

## Project Structure

| File       | Purpose                                  |
|------------|------------------------------------------|
| `main.c`   | Entry point and output                   |
| `lexer.c`  | File handling and token reading          |
| `token.c`  | Token classification                     |
| `lexer.h`  | Types and function declarations          |
| `test.c`   | Sample input                             |
| `Makefile` | Build rules                              |

## Build and Run

```bash
make
./lexer test.c
```

To remove build files:

```bash
make clean
```

## Sample

Input:

```c
int sum = a + b;
```

Output:

```
Token: int                  Type: Keyword
Token: sum                  Type: Identifier
Token: =                    Type: Operator
Token: a                    Type: Identifier
Token: +                    Type: Operator
Token: b                    Type: Identifier
Token: ;                    Type: Special Character
```

## Limitations

- Numbers such as `.5`, `1e+5`, `10L` and `2.5f` are not supported
- `...` is not recognised as a single token
- Multi-line `#define` is not handled
- Tokens longer than 99 characters are cut off
- No syntax checking (for example, bracket matching)

## What I Learned

- Reading a file character by character with `fgetc` and `ungetc`
- Splitting a program across multiple files
- Writing a Makefile
- The first stage of a compiler: lexical analysis

## Author

Dinesh Kumar S
