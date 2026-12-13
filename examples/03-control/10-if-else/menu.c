#include <stdio.h>

int main(void) {
    int choice = 0;
    printf("请点餐，输入编号 1 到 3：");
    if (scanf("%d", &choice) != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    switch (choice) {
    case 1:
        printf("您点的是米饭套餐。\n");
        break;
    case 2:
        printf("您点的是面条套餐。\n");
        break;
    case 3:
        printf("您点的是饺子套餐。\n");
        break;
    default:
        printf("没有这个编号。\n");
        break;
    }
    return 0;
}
