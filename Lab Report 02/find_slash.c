/*
 * CSE42P3 Compiler Design Lab - Experiment 02, Exercise 1
 * Recognise every '/' inside a C program and say what it is used for.
 */
#include <stdio.h>

int main(int argc, char *argv[])
{
    const char *fileName = (argc > 1) ? argv[1] : "sample.c";
    FILE *fp = fopen(fileName, "r");
    if (fp == NULL) {
        printf("Cannot open %s\n", fileName);
        return 1;
    }

    int c, next, line = 1, col = 0, count = 0;
    int inString = 0;          /* inside "..." */

    printf("Every '/' found in %s\n", fileName);
    printf("%-6s %-7s %s\n", "Line", "Column", "Meaning");
    printf("--------------------------------------------------\n");

    while ((c = fgetc(fp)) != EOF) {
        col++;
        if (c == '\n') { line++; col = 0; continue; }

        if (inString) {                          /* '/' inside a string */
            if (c == '\\') { fgetc(fp); col++; }
            else if (c == '"') inString = 0;
            else if (c == '/') {
                printf("%-6d %-7d %s\n", line, col, "character inside a string literal");
                count++;
            }
            continue;
        }
        if (c == '"') { inString = 1; continue; }
        if (c != '/') continue;

        next = fgetc(fp);
        if (next == '/') {                       /* single-line comment */
            printf("%-6d %-7d %s\n", line, col, "start of a single-line comment (//)");
            count += 2;
            while ((c = fgetc(fp)) != EOF && c != '\n')
                ;
            line++; col = 0;
        } else if (next == '*') {                /* multi-line comment */
            int startLine = line, startCol = col, prev = 0;
            col++;
            printf("%-6d %-7d %s\n", startLine, startCol, "start of a multi-line comment (/*)");
            count++;
            while ((c = fgetc(fp)) != EOF) {
                col++;
                if (c == '\n') { line++; col = 0; }
                if (prev == '*' && c == '/') {
                    printf("%-6d %-7d %s\n", line, col, "end of a multi-line comment (*/)");
                    count++;
                    break;
                }
                prev = c;
            }
        } else if (next == '=') {
            printf("%-6d %-7d %s\n", line, col, "divide-and-assign operator (/=)");
            count++; col++;
        } else {
            printf("%-6d %-7d %s\n", line, col, "division operator (/)");
            count++;
            ungetc(next, fp);
        }
    }
    fclose(fp);
    printf("--------------------------------------------------\n");
    printf("Total '/' characters found: %d\n", count);
    return 0;
}
