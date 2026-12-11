/*
 * CSE42P3 Compiler Design Lab - Experiment 01
 * Lexical analyser for a small C-like language.
 * It skips spaces, tabs, new lines and comments (// and / * * /),
 * limits identifiers to MAX_ID_LEN characters, and keeps a symbol table
 * with lookup() and insert().
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_ID_LEN  31      /* identifiers longer than this are cut */
#define MAX_SYMBOLS 100
#define MAX_TOKENS  500

/* token values */
#define KEYWORD    1
#define IDENTIFIER 2
#define NUMBER     3
#define OPERATOR   4
#define SEPARATOR  5

const char *tokenName[] = {"", "KEYWORD", "IDENTIFIER", "NUMBER",
                           "OPERATOR", "SEPARATOR"};

const char *keywords[] = {"int", "float", "char", "double", "void", "if",
                          "else", "while", "for", "do", "return", "break",
                          "continue", "main"};
const int keywordCount = sizeof(keywords) / sizeof(keywords[0]);

/* symbol table */
struct Symbol { char name[MAX_ID_LEN + 1]; int type; };
struct Symbol symtab[MAX_SYMBOLS];
int symCount = 0;

/* list of tokens found, printed as a table at the end */
struct Token { char lexeme[MAX_ID_LEN + 1]; int type; int line; int symIndex; };
struct Token tokens[MAX_TOKENS];
int tokCount = 0;

/* returns the position of name in the symbol table, or -1 (NULL) */
int lookup(const char *name)
{
    for (int i = 0; i < symCount; i++)
        if (strcmp(symtab[i].name, name) == 0)
            return i;
    return -1;
}

/* inserts name into the symbol table and returns its position */
int insert(const char *name, int type)
{
    strcpy(symtab[symCount].name, name);
    symtab[symCount].type = type;
    return symCount++;
}

int isKeyword(const char *word)
{
    for (int i = 0; i < keywordCount; i++)
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    return 0;
}

void addToken(const char *lexeme, int type, int line)
{
    int pos = -1;
    if (type == IDENTIFIER) {
        pos = lookup(lexeme);
        if (pos == -1)
            pos = insert(lexeme, type);
    }
    strcpy(tokens[tokCount].lexeme, lexeme);
    tokens[tokCount].type = type;
    tokens[tokCount].line = line;
    tokens[tokCount].symIndex = pos;
    tokCount++;
}

int main(int argc, char *argv[])
{
    const char *fileName = (argc > 1) ? argv[1] : "input.txt";
    FILE *fp = fopen(fileName, "r");
    if (fp == NULL) {
        printf("Cannot open %s\n", fileName);
        return 1;
    }

    char buf[256];
    int c, line = 1;

    while ((c = fgetc(fp)) != EOF) {
        /* blank or tab: do nothing */
        if (c == ' ' || c == '\t' || c == '\r')
            continue;

        /* new line: line = line + 1 */
        if (c == '\n') {
            line++;
            continue;
        }

        /* comments */
        if (c == '/') {
            int next = fgetc(fp);
            if (next == '/') {                    /* single-line comment */
                while ((c = fgetc(fp)) != EOF && c != '\n')
                    ;
                line++;
                continue;
            } else if (next == '*') {             /* multi-line comment */
                int prev = 0;
                while ((c = fgetc(fp)) != EOF) {
                    if (c == '\n') line++;
                    if (prev == '*' && c == '/') break;
                    prev = c;
                }
                continue;
            } else {                              /* division operator */
                ungetc(next, fp);
                addToken("/", OPERATOR, line);
                continue;
            }
        }

        /* digit: read the whole number and return NUMBER */
        if (isdigit(c)) {
            int i = 0;
            buf[i++] = (char)c;
            while ((c = fgetc(fp)) != EOF && (isdigit(c) || c == '.'))
                if (i < MAX_ID_LEN) buf[i++] = (char)c;
            buf[i] = '\0';
            ungetc(c, fp);
            addToken(buf, NUMBER, line);
            continue;
        }

        /* letter or underscore: keyword or identifier */
        if (isalpha(c) || c == '_') {
            int i = 0, cut = 0;
            buf[i++] = (char)c;
            while ((c = fgetc(fp)) != EOF && (isalnum(c) || c == '_')) {
                if (i < MAX_ID_LEN) buf[i++] = (char)c;
                else cut = 1;
            }
            buf[i] = '\0';
            ungetc(c, fp);
            if (cut)
                printf("Note: identifier on line %d cut to %d characters: %s\n",
                       line, MAX_ID_LEN, buf);
            addToken(buf, isKeyword(buf) ? KEYWORD : IDENTIFIER, line);
            continue;
        }

        /* operators, including two-character ones */
        if (strchr("+-*=<>!&|%", c)) {
            int next = fgetc(fp);
            buf[0] = (char)c;
            buf[1] = '\0';
            if ((next == '=' && strchr("+-*=<>!%", c)) ||
                (next == c && strchr("+-&|", c))) {
                buf[1] = (char)next;
                buf[2] = '\0';
            } else {
                ungetc(next, fp);
            }
            addToken(buf, OPERATOR, line);
            continue;
        }

        /* separators / punctuation */
        if (strchr("(){}[];,", c)) {
            buf[0] = (char)c;
            buf[1] = '\0';
            addToken(buf, SEPARATOR, line);
            continue;
        }

        printf("Line %d: unknown character '%c'\n", line, c);
    }
    fclose(fp);

    /* print the complete token table */
    printf("\n%-5s %-32s %-11s %-12s %s\n", "Line", "Lexeme", "Token",
           "Token value", "Symbol table entry");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < tokCount; i++) {
        printf("%-5d %-32s %-11s %-12d ", tokens[i].line, tokens[i].lexeme,
               tokenName[tokens[i].type], tokens[i].type);
        if (tokens[i].symIndex >= 0)
            printf("%d\n", tokens[i].symIndex);
        else
            printf("-\n");
    }

    printf("\nSymbol table\n");
    printf("------------------------------\n");
    printf("%-7s %s\n", "Index", "Identifier");
    for (int i = 0; i < symCount; i++)
        printf("%-7d %s\n", i, symtab[i].name);

    printf("\nTotal tokens: %d\n", tokCount);
    return 0;
}
