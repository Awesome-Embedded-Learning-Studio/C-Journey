#include <stdio.h>
#include <stdlib.h>

static void release(int* p) {
    free(p);
}

int main(void) {
    int* p = malloc(sizeof *p);
    *p = 7;

    release(p);
    release(p);

    printf("两次都走完了\n");

    return 0;
}
