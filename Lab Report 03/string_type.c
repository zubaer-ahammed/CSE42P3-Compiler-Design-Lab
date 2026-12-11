/*
 * CSE42P3 Compiler Design Lab - Experiment 03, Exercise 1
 * Recognise any type of string: say what kind of C lexeme it is.
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

const char *keywords[] = {"int", "float", "char", "double", "void", "if", "else",
                          "while", "for", "do", "return", "break", "continue",
                          "switch", "case", "struct", "long", "short", "const"};
const char *operators[] = {"+", "-", "*", "/", "%", "=", "==", "!=", "<", ">",
                           "<=", ">=", "&&", "||", "!", "++", "--", "+=", "-="};

int inList(const char *s, const char *list[], int n)
{
    for (int i = 0; i < n; i++)
        if (strcmp(s, list[i]) == 0)
            return 1;
    return 0;
}

const char *classify(const char *s)
{
    int len = (int)strlen(s), i;

    if (len == 0)
        return "empty string";
    if (inList(s, keywords, sizeof keywords / sizeof keywords[0]))
        return "keyword";
    if (inList(s, operators, sizeof operators / sizeof operators[0]))
        return "operator";
    if (len >= 2 && s[0] == '"' && s[len - 1] == '"')
        return "string literal";
    if (len == 3 && s[0] == '\'' && s[2] == '\'')
        return "character constant";

    if (isalpha((unsigned char)s[0]) || s[0] == '_') {         /* identifier */
        for (i = 1; i < len; i++)
            if (!isalnum((unsigned char)s[i]) && s[i] != '_')
                return "invalid string (bad character in a name)";
        return "identifier";
    }

    if (isdigit((unsigned char)s[0])) {                         /* number */
        int dots = 0;
        for (i = 0; i < len; i++) {
            if (s[i] == '.') dots++;
            else if (!isdigit((unsigned char)s[i]))
                return "invalid string (a name cannot start with a digit)";
        }
        if (dots == 0) return "integer constant";
        if (dots == 1 && s[len - 1] != '.') return "real (floating-point) constant";
        return "invalid number";
    }
    return "invalid string";
}

int main(void)
{
    char s[100];

    printf("String type recogniser (type exit to stop)\n\n");
    while (1) {
        printf("Enter a string: ");
        if (fgets(s, sizeof s, stdin) == NULL)
            break;
        s[strcspn(s, "\n")] = '\0';
        if (strcmp(s, "exit") == 0)
            break;
        printf("  -> %s\n", classify(s));
    }
    return 0;
}
