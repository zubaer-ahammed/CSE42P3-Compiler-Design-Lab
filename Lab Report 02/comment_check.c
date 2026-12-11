/*
 * CSE42P3 Compiler Design Lab - Experiment 02
 * Identify whether a given line is a comment or not.
 */
#include <stdio.h>
#include <string.h>

int main(void)
{
    char line[256];

    printf("Comment checker (type exit to stop)\n\n");
    while (1) {
        printf("Enter a line: ");
        if (fgets(line, sizeof line, stdin) == NULL)
            break;
        line[strcspn(line, "\n")] = '\0';       /* remove the new line */
        if (strcmp(line, "exit") == 0)
            break;

        /* skip leading spaces and tabs */
        int i = 0;
        while (line[i] == ' ' || line[i] == '\t')
            i++;

        int len = (int)strlen(line);
        if (line[i] == '/' && line[i + 1] == '/') {
            printf("  -> It is a single-line comment.\n\n");
        } else if (line[i] == '/' && line[i + 1] == '*') {
            /* a multi-line comment must be closed with  * /  at the end */
            if (len - i >= 4 && line[len - 2] == '*' && line[len - 1] == '/')
                printf("  -> It is a multi-line comment.\n\n");
            else
                printf("  -> Not a comment: /* is not closed with */.\n\n");
        } else if (strstr(line, "//") != NULL || strstr(line, "/*") != NULL) {
            printf("  -> Not a comment line: it is code with a comment after it.\n\n");
        } else {
            printf("  -> It is not a comment.\n\n");
        }
    }
    return 0;
}
