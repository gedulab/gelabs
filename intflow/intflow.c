/* signed_overflow_demo.c
 * 演示有符号整数溢出是未定义行为（UB），
 * 以及编译器如何利用 UB 删除"靠回绕检测溢出"的代码。
 *
 * 编译方式（见下文）：
 *   gcc -O0                 -o demo_O0        signed_overflow_demo.c
 *   gcc -O2                 -o demo_O2        signed_overflow_demo.c
 *   gcc -O2 -fwrapv         -o demo_O2_wrapv  signed_overflow_demo.c
 */
#include <stdio.h>
#include <limits.h>

/* 演示 1：用"结果小于操作数"检测加法溢出。
 * 这是依赖二进制补码回绕的写法。但有符号溢出是 UB，
 * 编译器可以假定 x + 1 不会溢出，从而把函数折叠为 return 0。
 */
int overflow_check(int x) {
    return (x + 1 < x);          /* 期望：x == INT_MAX 时返回 1 */
}

/* 演示 2：Autoconf 风格的"长度 + 额外长度"溢出检查。
 * 在"无溢出"假设下，total < len 等价于 extra < 0，
 * 编译器可能把它简化为 return extra < 0。
 */
int len_add_ok(int len, int extra) {
    int total = len + extra;
    return (total < len);        /* 期望：溢出时返回 1 */
}

/* 演示 3：INT_MIN 的绝对值。
 * -INT_MIN 不可表示，是有符号溢出 UB。
 */
int my_abs(int x) {
    return x < 0 ? -x : x;
}

int main(void) {
    volatile int vmax = INT_MAX;  /* volatile 阻止 main 内常量折叠 */
    volatile int vmin = INT_MIN;
    volatile int one  = 1;

    printf("demo1 overflow_check(INT_MAX) = %d\n", overflow_check(vmax));
    printf("demo2 len_add_ok(INT_MAX, 1) = %d\n", len_add_ok(vmax, one));
    printf("demo3 my_abs(INT_MIN)        = %d\n", my_abs(vmin));
    return 0;
}
