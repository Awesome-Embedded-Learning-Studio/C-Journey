#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int* data = malloc(2 * sizeof(int));
    if (data == NULL) {
        return 1;
    }
    data[0] = 7;
    data[1] = 8;
    printf("头一个是 %d\n", data[0]);
    free(data);
    data = NULL;
    return 0;
}
