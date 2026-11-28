#include <stdio.h>

int main(void) {
    char word[] = "Li Lei";
    int slots = (int)sizeof(word);

    for (int i = 0; i < slots; i++) {
        if (word[i] == '\0') {
            printf("word[%d] 是结尾的 0，编码 %d\n", i, word[i]);
        } else if (word[i] == ' ') {
            printf("word[%d] 是空格，编码 %d\n", i, word[i]);
        } else {
            printf("word[%d] 是 %c，编码 %d\n", i, word[i], word[i]);
        }
    }

    printf("sizeof 数出来一共 %d 格\n", slots);

    return 0;
}
