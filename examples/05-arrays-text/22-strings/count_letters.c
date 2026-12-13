#include <stdio.h>

int main(void) {
    char line[] = "practice makes perfect";
    int count = 0;
    for (int i = 0; line[i] != '\0'; i = i + 1) {
        if ((line[i] >= 'a' && line[i] <= 'z') || (line[i] >= 'A' && line[i] <= 'Z')) {
            count = count + 1;
        }
    }
    printf("这句话是 %s\n", line);
    printf("字母有 %d 个\n", count);
    return 0;
}
