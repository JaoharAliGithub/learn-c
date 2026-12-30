#include <stdio.h>

int main(void) {
    int c;
    int cont = 1;
    int size = 20;
    int sizes[size];
    for (int i = 0; i < size; i++) {
        sizes[i] = 0;
    }
    while (cont) {
        int new = 0;
        if ((c = getchar()) &&
            (c != ' ' && c != '\n' && c != '\t' && c != EOF)) {
            putchar(c);
            new += 1;
            while ((c = getchar()) && (c != ' ' && c != '\n' && c != '\t')) {
                putchar(c);
                new += 1;
            }
            sizes[new] += 1;
            putchar('\n');
        } else if (!(c != ' ' && c != '\n' && c != '\t') && c != EOF) {
            cont = 1;
        } else {
            cont = 0;
        }
    }

    for (int i = 0; i < size; i++) {
        printf("words of length:");
        printf("%d", i);
        for (int j = 0; j < sizes[i]; j++) {
            printf("*");
        }
        printf("\n");
    }

    return 0;
}
