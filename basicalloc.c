
#define ALLOCSIZE 10000          /* size of available space */
static char allocbuf[ALLOCSIZE]; /* storage */
static char *allocp = allocbuf;  /* init to start of char array */
char *alloc(int n) {
    char *user = allocp;
    /* if curr offset + n <= ALLOCSIZE*/
    if ((allocp - allocbuf) + n <= ALLOCSIZE) {
        allocp += n;
        return user;
    } else {
        return 0;
    }
}

void afree(char *p) {
    int size = 0;
    while (*p != '\0') {
        size++;
        p++;
    }
    p -= size;
}

int main(void) { return 0; }