#include <stdio.h>

int main(void) {
    int table[3][3] = {{90, 85, 72}, {78, 91, 64}, {88, 73, 95}};
    for (int student = 0; student < 3; student = student + 1) {
        int sum = 0;
        printf("学生 %d：", student + 1);
        for (int course = 0; course < 3; course = course + 1) {
            printf("%4d", table[student][course]);
            sum = sum + table[student][course];
        }
        printf("  小计 %d\n", sum);
    }
    return 0;
}
