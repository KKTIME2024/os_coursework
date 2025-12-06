# 内存管理项目 Makefile

# 编译器设置
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
INCLUDES = -I.

# 目标文件
TARGETS = memory_consumption memory_management_test test_script

# 源文件
MM_SRC = src/memory_management.c
MM_OBJ = $(MM_SRC:.c=.o)
MM_TEST_SRC = tests/memory_management_test.c
MM_TEST_OBJ = $(MM_TEST_SRC:.c=.o)
MC_SRC = src/memory_consumption.c
MC_OBJ = $(MC_SRC:.c=.o)
TS_SRC = tests/test_script.c
TS_OBJ = $(TS_SRC:.c=.o)

# 默认目标
all: $(TARGETS)

# 编译内存消耗监控程序
memory_consumption: $(MC_OBJ)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $^

# 编译内存管理测试程序
memory_management_test: $(MM_OBJ) $(MM_TEST_OBJ)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $^

# 编译简单测试脚本
test_script: $(TS_OBJ)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $^

# 编译规则
%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c -o $@ $<

# 清理
clean:
	rm -f $(TARGETS)
	rm -f src/*.o
	rm -f tests/*.o

# 运行内存管理测试
run_mm_test:
	./memory_management_test

# 运行内存消耗测试
run_mc_test:
	./memory_consumption 10

# 运行简单测试脚本
run_ts_test:
	./test_script

.PHONY: all clean run_mm_test run_mc_test run_ts_test