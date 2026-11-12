/* packet_len_demo.c —— 第 2 节：固定 4 字节头，攻击者控制总长度
 *
 * 演示真实协议解析中的无符号减法下溢：
 *   payload_len = total_len - HEADER_SIZE
 * 当攻击者发送 total_len < HEADER_SIZE 时，payload_len 回绕成巨大值。
 *
 * 编译：gcc -O0 -o packet_len packet_len_demo.c
 * 运行：./packet_len
 */
#include <stdio.h>
#include <stdint.h>

#define HEADER_SIZE   4u
#define MAX_TOTAL     (1u << 20)   /* 协议规定总长度不超过 1 MiB */
#define LOCAL_BUF     1024u        /* 模拟下游的本地缓冲区 */

/* ---------- 有漏洞的版本 ---------- */
static int parse_packet_vulnerable(uint32_t total_len) {
    /* 只检查上限，没有检查 total_len >= HEADER_SIZE */
    if (total_len > MAX_TOTAL) {
        printf("  [vuln] total_len 超过 1 MiB，拒绝\n");
        return -1;
    }

    /* 下溢点：total_len < 4 时，payload_len 回绕成接近 UINT32_MAX 的值 */
    uint32_t payload_len = total_len - HEADER_SIZE;

    printf("  [vuln] total_len=%u, payload_len=%u (0x%08X)\n",
           total_len, payload_len, payload_len);

    /* 模拟 malloc：不实际分配 4 GiB，只打印将要发生的事 */
    if (payload_len > MAX_TOTAL) {
        printf("  [vuln] 下游若执行 malloc(%u) + recv/memcpy(..., %u)：\n",
               payload_len, payload_len);
        printf("         - malloc 可能返回 NULL（未检查则空指针解引用）\n");
        printf("         - 或分配巨大虚拟内存后，recv/memcpy 越界写\n");
        printf("         - 本地缓冲区只有 %u 字节，越界量 = %u 字节\n",
               LOCAL_BUF, payload_len - LOCAL_BUF);
    } else {
        printf("  [vuln] 下游 malloc(%u) + 复制 %u 字节 —— 正常路径\n",
               payload_len, payload_len);
    }
    return 0;
}

/* ---------- 修复后的版本 ---------- */
static int parse_packet_fixed(uint32_t total_len) {
    if (total_len > MAX_TOTAL) {
        printf("  [fixed] total_len 超过 1 MiB，拒绝\n");
        return -1;
    }
    /* 关键修复：先检查下界，再做减法 */
    if (total_len < HEADER_SIZE) {
        printf("  [fixed] total_len=%u < HEADER_SIZE=%u，拒绝\n",
               total_len, HEADER_SIZE);
        return -1;
    }

    uint32_t payload_len = total_len - HEADER_SIZE;
    printf("  [fixed] total_len=%u, payload_len=%u —— 正常路径\n",
           total_len, payload_len);
    return 0;
}

int main(void) {
    uint32_t total_len;

    printf("固定头大小 HEADER_SIZE = %u 字节\n", HEADER_SIZE);
    printf("协议上限 MAX_TOTAL = %u 字节\n\n", MAX_TOTAL);

    while (1) {
        printf("请输入包总长度（输入 0 退出）: ");
        if (scanf("%u", &total_len) != 1 || total_len == 0) {
            break;
        }
        printf("\n--- 有漏洞的解析 ---\n");
        parse_packet_vulnerable(total_len);
        printf("--- 修复后的解析 ---\n");
        parse_packet_fixed(total_len);
        printf("\n");
    }
    return 0;
}
