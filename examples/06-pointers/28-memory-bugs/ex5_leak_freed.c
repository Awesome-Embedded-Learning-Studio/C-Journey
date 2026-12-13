#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int* p = malloc(sizeof(int) * 8);
    if (p == NULL) {
        return 1;
    }
    for (int i = 0; i < 8; i = i + 1) {
        p[i] = i * 2;
    }
    printf("存好了 8 个数\n");
    free(p);
    p = NULL;
    return 0;
}
