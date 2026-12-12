#include <stdio.h>

int main(void) {
    char motto[] = "score counts";
    printf("换之前是 %s\n", motto);
    for (int i = 0; motto[i] != '\0'; i = i + 1) {
        if (motto[i] >= 'a' && motto[i] <= 'z') {
            motto[i] = (char)(motto[i] - 'a' + 'A');
        }
    }
    printf("换之后是 %s\n", motto);
    return 0;
}
