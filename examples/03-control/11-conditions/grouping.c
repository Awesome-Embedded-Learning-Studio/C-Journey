#include <stdio.h>

int main(void) {
    int a = 0;
    int b = 1;
    int c = 1;

    int left = (a > 0 && b > 0) || c > 0;  /* C 默认这样分组，括号只是写出来 */
    int right = a > 0 && (b > 0 || c > 0); /* 括号把后两个比较绑在一起 */

    printf("不加括号时的判断：%d\n", left);
    printf("加了括号以后的判断：%d\n", right);

    return 0;
}
