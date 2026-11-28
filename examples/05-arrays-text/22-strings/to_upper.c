#include <stdio.h>

int main(void) {
    char word[16];

    printf("敲一个英文单词：\n");
    scanf("%15s", word);

    for (int i = 0; word[i] != '\0'; i++) {
        if (word[i] >= 'a' && word[i] <= 'z') {
            word[i] = (char)(word[i] - 'a' + 'A');
        }
    }

    printf("大写是 %s\n", word);

    return 0;
}
