#include <limits.h>
#include <stdio.h>

void fn1() {
    int c;

    while ((c = getchar()) != EOF) {
        putchar(c);

        if (c == EOF) {
            putchar(c);
        }
    }
}

int main(void) {
    putchar(EOF);
    return 0;
}
