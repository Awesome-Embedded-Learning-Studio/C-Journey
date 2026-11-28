#include <stdio.h>

int main(void) {
    char word[16];

    printf("敲一个英文单词：\n");
    scanf("%15s", word);
    printf("你敲的是 %s\n", word);

    return 0;
}
