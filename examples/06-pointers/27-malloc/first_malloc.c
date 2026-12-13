#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n = 0;
    int got = 0;
    int* p = NULL;
    printf("要装几个整数？");
    got = scanf("%d", &n);
    if (got != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    if (n <= 0) {
        printf("个数得是正数，程序停下。\n");
        return 1;
    }
    p = malloc(sizeof(int) * n);
    if (p == NULL) {
        printf("内存没申请到，程序停下。\n");
        return 1;
    }
    for (int i = 0; i < n; i = i + 1) {
        p[i] = i + 1;
    }
    for (int i = 0; i < n; i = i + 1) {
        printf("%d ", p[i]);
    }
    printf("\n");
    free(p);
    p = NULL;
    return 0;
}
