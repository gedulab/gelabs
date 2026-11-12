# Makefile —— 整数安全讲义：有符号溢出 UB 演示
#
# 用法：
#   make             # 编译全部变体
#   make run         # 依次运行 O0 / O2 / O2-wrapv，观察输出差异
#   make run-ubsan   # 用 UBSan 运行，定位具体 UB 行号（会 abort）
#   make asm         # 生成 build/*.s，对比 overflow_check 是否被删除
#   make clean       # 清理 build/ 下所有产物
#
# 可覆盖变量：
#   make CC=clang
#   make OPT=-O3

CC      ?= gcc
OPT     ?= -O2
WARN    := -Wall -Wextra
STD     := -std=c11
SRC     := intflow.c
BUILD   := build

# 三个对比变体 + UBSan 变体
BIN_O0      := $(BUILD)/intflow_O0
BIN_O2      := $(BUILD)/intflow_O2
BIN_WRAPV   := $(BUILD)/intflow_O2_wrapv
BIN_UBSAN   := $(BUILD)/intflow_ubsan

# UBSan：-O1 足以触发优化，同时保留可读的行号信息
UBSAN_FLAGS := -O1 -fsanitize=undefined -fno-sanitize-recover=all -g

.PHONY: all run run-o0 run-o2 run-wrapv run-ubsan asm clean help

all: $(BIN_O0) $(BIN_O2) $(BIN_WRAPV) $(BIN_UBSAN)

# ---- 编译规则 ----------------------------------------------------------

$(BUILD):
	mkdir -p $(BUILD)

$(BIN_O0): $(SRC) | $(BUILD)
	$(CC) $(STD) $(WARN) -O0 -o $@ $<

$(BIN_O2): $(SRC) | $(BUILD)
	$(CC) $(STD) $(WARN) $(OPT) -o $@ $<

$(BIN_WRAPV): $(SRC) | $(BUILD)
	$(CC) $(STD) $(WARN) $(OPT) -fwrapv -o $@ $<

$(BIN_UBSAN): $(SRC) | $(BUILD)
	$(CC) $(STD) $(WARN) $(UBSAN_FLAGS) -o $@ $<

# ---- 运行规则 ----------------------------------------------------------

run: run-o0 run-o2 run-wrapv
	@echo
	@echo "== 对照：demo1/demo2 在 -O2 下由 1 变 0，-fwrapv 恢复为 1 =="

run-o0: $(BIN_O0)
	@echo "---- -O0 ----"
	@./$(BIN_O0)

run-o2: $(BIN_O2)
	@echo "---- $(OPT) ----"
	@./$(BIN_O2)

run-wrapv: $(BIN_WRAPV)
	@echo "---- $(OPT) -fwrapv ----"
	@./$(BIN_WRAPV)

# UBSan 命中 UB 会以非零码退出，这里用 '-' 前缀让 make 继续
run-ubsan: $(BIN_UBSAN)
	@echo "---- UBSan（预期在第一次 UB 处 abort）----"
	-@./$(BIN_UBSAN)

# ---- 汇编对比 ----------------------------------------------------------

asm: $(SRC) | $(BUILD)
	$(CC) $(STD) $(OPT) -S -o $(BUILD)/demo_O2.s $(SRC)
	$(CC) $(STD) $(OPT) -fwrapv -S -o $(BUILD)/demo_O2_wrapv.s $(SRC)
	@echo
	@echo "== overflow_check 在 -O2 下 =="
	@sed -n '/^overflow_check:/,/^\s*\.size/p' $(BUILD)/demo_O2.s
	@echo
	@echo "== overflow_check 在 -O2 -fwrapv 下 =="
	@sed -n '/^overflow_check:/,/^\s*\.size/p' $(BUILD)/demo_O2_wrapv.s

# ---- 清理 --------------------------------------------------------------

clean:
	rm -rf $(BUILD)

# ---- 帮助 --------------------------------------------------------------

help:
	@sed -n '2,20p' Makefile
