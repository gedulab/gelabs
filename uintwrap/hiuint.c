/* wrap_tiny.c —— 20 行感受无符号回绕 */
#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint8_t c;

    /* 1. 上溢：255 + 1 = 0 */
    c = 255;
    c = c + 1;
    printf("uint8_t: 255 + 1 = %u\n", c);

    /* 2. 下溢：0 - 1 = 255 */
    c = 0;
    c = c - 1;
    printf("uint8_t: 0 - 1   = %u\n", c);

    /* 3. 不是“饱和”，是模 256：200 + 100 = 44 */
    c = 200;
    c = c + 100;
    printf("uint8_t: 200 + 100 = %u\n", c);

    /* 4. 计数器走到头又回来 */
    printf("uint8_t 计数: ");
    c = 250;
    for (int i = 0; i < 10; i++) {
        printf("%u ", c);
        c = c + 1;
    }
    printf("\n");

    /* 5. 同样的规则在 32 位上：2 - 4 = 4294967294 */
    uint32_t t = 2;
    t = t - 4;
    printf("uint32_t: 2 - 4 = %u\n", t);

    return 0;
}
