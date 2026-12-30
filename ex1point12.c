#include <stdio.h>

int main(void) {
    int c;
    int cont = 1;
    while (cont) {
        if ((c = getchar()) &&
            (c != ' ' && c != '\n' && c != '\t' && c != EOF)) {
            putchar(c);
            while ((c = getchar()) && (c != ' ' && c != '\n' && c != '\t')) {
                putchar(c);
            }
            putchar('\n');
        } else if (!(c != ' ' && c != '\n' && c != '\t') && c != EOF) {
            cont = 1;
        } else {
            cont = 0;
        }
    }

    return 0;
}
