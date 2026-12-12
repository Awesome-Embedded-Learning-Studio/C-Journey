#include <stdio.h>

int main(void) {
    printf("int 占 %zu 个字节\n", sizeof(int));
    printf("char 占 %zu 个字节\n", sizeof(char));
    printf("float 占 %zu 个字节\n", sizeof(float));
    printf("double 占 %zu 个字节\n", sizeof(double));
    return 0;
}
