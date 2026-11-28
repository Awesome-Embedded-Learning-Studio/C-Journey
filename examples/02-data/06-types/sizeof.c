#include <stdio.h>

int main(void) {
    printf("int 占 %zu 个字节\n", sizeof(int));
    printf("double 占 %zu 个字节\n", sizeof(double));
    printf("char 占 %zu 个字节\n", sizeof(char));
    return 0;
}
