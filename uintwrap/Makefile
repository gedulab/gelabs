# 原：
# SRC_WRAP := unsigned_wrap_demo.c
# BIN_WRAP := $(BUILD)/wrap
# run-wrap: $(BIN_WRAP) ...

# 改为：
SRC_PACKET := uintwrap.c
BIN_PACKET := packet

$(BIN_PACKET): $(SRC_PACKET) | $(BUILD)
	$(CC) $(STD) $(WARN) -O0 -o $@ $<

run-packet: $(BIN_PACKET)
	@echo "---- 无符号下溢：固定 4 字节头，攻击者控制总长度 ----"
	@echo "    建议手动输入 100（正常）和 2（下溢），再输入 0 退出"
	@./$(BIN_PACKET)

# run 目标里把 run-wrap 换成 run-packet：
run: run-packet run-o0 run-o2 run-wrapv
	@echo
	@echo "== 注意：demo1 在 -O0 即为 0，是 front-end fold 利用 UB 的结果；"
	@echo "   demo2 在 -O0 为 1、-O2 为 0，是优化器 VRP 利用 UB 的结果。"
	@echo "   对照上面的 packet 演示：无符号下溢在任何优化级别都确定。=="
