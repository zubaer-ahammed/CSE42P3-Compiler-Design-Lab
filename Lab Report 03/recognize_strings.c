/*
 * CSE42P3 Compiler Design Lab - Experiment 03
 * Recognise strings under the patterns  a,  a*,  a*b+  and  abb
 * using one DFA (transition diagram) over the alphabet {a, b}.
 */
#include <stdio.h>
#include <string.h>

#define DEAD -1

/*
 * States
 *  q0 : start, empty string        -> a*
 *  q1 : "a"                        -> a, a*
 *  q2 : "aa", "aaa", ...           -> a*
 *  q3 : "ab"                       -> a*b+
 *  q4 : b+ or a(a+)b+ or abbb+...  -> a*b+
 *  q5 : "abb"                      -> abb, a*b+
 */
int delta[6][2] = {
    /*        a      b   */
    /* q0 */ {1,     4},
    /* q1 */ {2,     3},
    /* q2 */ {2,     4},
    /* q3 */ {DEAD,  5},
    /* q4 */ {DEAD,  4},
    /* q5 */ {DEAD,  4},
};

/* patterns accepted in each final state */
const char *acceptedUnder[6] = {
    "a*", "a, a*", "a*", "a*b+", "a*b+", "abb, a*b+"
};

int main(void)
{
    char s[100];

    printf("String recogniser for a, a*, a*b+ and abb (type exit to stop)\n\n");
    while (1) {
        printf("Enter a string: ");
        if (fgets(s, sizeof s, stdin) == NULL)
            break;
        s[strcspn(s, "\n")] = '\0';
        if (strcmp(s, "exit") == 0)
            break;

        int state = 0;
        printf("  Path: q0");
        for (int i = 0; s[i] != '\0' && state != DEAD; i++) {
            if (s[i] == 'a')
                state = delta[state][0];
            else if (s[i] == 'b')
                state = delta[state][1];
            else
                state = DEAD;               /* symbol not in {a, b} */
            if (state == DEAD)
                printf(" -%c-> dead", s[i]);
            else
                printf(" -%c-> q%d", s[i], state);
        }
        printf("\n");

        if (state == DEAD)
            printf("  -> \"%s\" is not accepted.\n\n", s);
        else
            printf("  -> \"%s\" is accepted under %s\n\n", s, acceptedUnder[state]);
    }
    return 0;
}
