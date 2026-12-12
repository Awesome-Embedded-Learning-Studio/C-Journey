#include <stdio.h>

struct student {
    char name[20];
    int score;
};

void print_record(const struct student* p) {
    printf("%s：%d\n", p->name, p->score);
}

int main(void) {
    struct student a = {"Li Lei", 92};

    print_record(&a);
    printf("整条记录占 %zu 个字节，递过去的指针占 %zu 个字节\n", sizeof(a),
           sizeof(struct student*));
    return 0;
}
