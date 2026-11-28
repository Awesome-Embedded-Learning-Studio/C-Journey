#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    size_t bytes = SIZE_MAX / 2;

    printf("想申请 %zu 个字节\n", bytes);

    int* scores = malloc(bytes);
    if (scores == NULL) {
        printf("没申请下来，scores 是 NULL\n");
        return 1;
    }

    free(scores);

    return 0;
}
