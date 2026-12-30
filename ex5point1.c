#include <ctype.h>
#include <stdio.h>

#define BUFSIZE 100

int buf[BUFSIZE]; /* characters that were pushed back */
int bufp = 0;     /* next free position in buf */

int getch(void) { /* get a character, maybe a pushed-back one */
    return (bufp > 0) ? buf[--bufp] : getchar();
}

void ungetch(int c) { /* push a character back */
    if (bufp >= BUFSIZE)
        printf("ungetch: too many characters\n");
    else
        buf[bufp++] = c;
}

int getint(int *pn) {

    int c, sign;
    while (isspace(c = getch())) /* skip white space */
        ;
    if (!isdigit(c) && c != EOF && c != '+' && c != '-') {
        ungetch(c);
        return 0;
    }
    sign = (c == '-') ? -1 : 1;
    if (c == '+' || c == '-') {
        c = getch();
    }
    for (*pn = 0; isdigit(c); c = getch()) {
        *pn = 10 * *pn + (c - '0');
    }
    *pn *= sign;
    if (c != EOF) {
        ungetch(c);
    }
    return c;
}

int main(void) {
    int n, result;

    while ((result = getint(&n)) != EOF && result != 0)
        printf("got %d\n", n);

    return 0;
}