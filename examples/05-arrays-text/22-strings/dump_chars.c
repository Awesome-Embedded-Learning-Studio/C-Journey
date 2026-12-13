#include <stdio.h>

int main(void) {
    char word[] = "Li Lei";
    int slots = (int)sizeof(word);
    for (int i = 0; i < slots; i = i + 1) {
        printf("word[%d] 装的是 %d\n", i, word[i]);
    }
    return 0;
}
