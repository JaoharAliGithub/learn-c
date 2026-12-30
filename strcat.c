#include <stdio.h>

void arrstrcat(char s[], char t[]) {
    int i, j;
    i = j = 0;
    while (s[i] != '\0') {
        i++;
    }
    while ((s[i++] = t[j++]) != '\0')
        ;

    printf(s);
}

void ptrstrcat(char *s, char *t) {
    char *init = s;
    while (*s != '\0') {
        s++;
    }
    while ((*s++ = *t++) != '\0')
        ;
    printf("%s\n", init);
}

int main(void) {
    char a[50] = "aaaaa";
    char b[6] = "bbbbb";

    char *c = &a;
    char *d = &b;

    ptrstrcat(c, d);
    return 0;
}