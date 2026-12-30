#include <stdio.h>

int main(void) {
    int age;

    printf("Hello! How old are you? ");
    if (scanf("%d", &age) != 1) {
        printf("That wasn't a number.\n");
        return 1;
    }

    printf("Next year you'll be %d.\n", age + 1);
    return 0;
}
