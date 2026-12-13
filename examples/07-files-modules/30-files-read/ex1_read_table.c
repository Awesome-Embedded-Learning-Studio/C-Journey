#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    FILE* f = fopen("my_table.txt", "r");
    if (f == NULL) {
        perror("my_table.txt");
        return 1;
    }

    char line[64];
    int count = 0;
    int sum = 0;
    int lineno = 0;

    while (fgets(line, sizeof(line), f) != NULL) {
        lineno = lineno + 1;

        int length = strlen(line);
        if (length > 0 && line[length - 1] == '\n') {
            line[length - 1] = '\0';
            length = length - 1;
        }

        int cut = -1;
        for (int i = length - 1; i >= 0; i = i - 1) {
            if (line[i] == ' ') {
                cut = i;
                break;
            }
        }

        if (cut <= 0) {
            printf("第 %d 行不是“姓名 成绩”的样子，跳过了。\n", lineno);
            continue;
        }

        char* digits = line + cut + 1;
        errno = 0;
        char* end;
        long value = strtol(digits, &end, 10);

        if (end == digits || *end != '\0' || errno == ERANGE) {
            printf("第 %d 行不是“姓名 成绩”的样子，跳过了。\n", lineno);
            continue;
        }

        if (value < 0 || value > 100) {
            printf("第 %d 行的成绩不在 0 到 100 之间，跳过了。\n", lineno);
            continue;
        }

        sum = sum + value;
        count = count + 1;
    }

    fclose(f);

    if (count == 0) {
        printf("一行都没读成，平均分算不出来。\n");
        return 1;
    }

    printf("人数：%d\n", count);
    printf("平均分：%.1f\n", (double)sum / count);
    return 0;
}
