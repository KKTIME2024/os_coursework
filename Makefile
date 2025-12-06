# 内存管理项目 Makefile

# 编译器设置
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
INCLUDES = -I. -Iinclude

# 目标文件
TARGETS = memory_consumption memory_management_test test_script comprehensive_test boundary_test demo_memory_management dynamic_expansion_test simple_expansion_test return_to_os_test mmap_test

# 源文件
MM_SRC = src/memory_management.c
MM_OBJ = $(MM_SRC:.c=.o)
MM_TEST_SRC = tests/memory_management_test.c
MM_TEST_OBJ = $(MM_TEST_SRC:.c=.o)
MC_SRC = src/memory_consumption.c
MC_OBJ = $(MC_SRC:.c=.o)
TS_SRC = tests/test_script.c
TS_OBJ = $(TS_SRC:.c=.o)
COMPREHENSIVE_TEST_SRC = tests/comprehensive_test.c
COMPREHENSIVE_TEST_OBJ = $(COMPREHENSIVE_TEST_SRC:.c=.o)
BOUNDARY_TEST_SRC = tests/boundary_test.c
BOUNDARY_TEST_OBJ = $(BOUNDARY_TEST_SRC:.c=.o)
DYNAMIC_EXPANSION_TEST_SRC = tests/dynamic_expansion_test.c
DYNAMIC_EXPANSION_TEST_OBJ = $(DYNAMIC_EXPANSION_TEST_SRC:.c=.o)
SIMPLE_EXPANSION_TEST_SRC = tests/simple_expansion_test.c
SIMPLE_EXPANSION_TEST_OBJ = $(SIMPLE_EXPANSION_TEST_SRC:.c=.o)
DEMO_SRC = demo_memory_management.c
DEMO_OBJ = $(DEMO_SRC:.c=.o)
RETURN_TO_OS_TEST_SRC = tests/return_to_os_test.c
RETURN_TO_OS_TEST_OBJ = $(RETURN_TO_OS_TEST_SRC:.c=.o)
MMAP_TEST_SRC = tests/mmap_test.c
MMAP_TEST_OBJ = $(MMAP_TEST_SRC:.c=.o)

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

# 编译综合测试程序
comprehensive_test: $(MM_OBJ) $(COMPREHENSIVE_TEST_OBJ)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $^

# 编译边界测试程序
boundary_test: $(MM_OBJ) $(BOUNDARY_TEST_OBJ)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $^

# 编译演示程序
demo_memory_management: $(MM_OBJ) $(DEMO_OBJ)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $^

# 编译动态扩展测试程序
dynamic_expansion_test: $(MM_OBJ) $(DYNAMIC_EXPANSION_TEST_OBJ)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $^

# 编译简单动态扩展测试程序
simple_expansion_test: $(MM_OBJ) $(SIMPLE_EXPANSION_TEST_OBJ)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $^

# 编译内存返回操作系统测试程序
return_to_os_test: $(MM_OBJ) $(RETURN_TO_OS_TEST_OBJ)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $^

# 编译mmap测试程序
mmap_test: $(MM_OBJ) $(MMAP_TEST_OBJ)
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

# 运行综合测试
run_comprehensive_test:
	./comprehensive_test

# 运行边界测试
run_boundary_test:
	./boundary_test

# 运行演示程序
run_demo:
	./demo_memory_management

# 运行内存返回操作系统测试
run_return_to_os_test:
	./return_to_os_test

# 运行动态扩展测试
run_dynamic_expansion_test:
	./dynamic_expansion_test

# 运行简单动态扩展测试
run_simple_expansion_test:
	./simple_expansion_test

# 运行mmap测试
run_mmap_test:
	./mmap_test

.PHONY: all clean run_mm_test run_mc_test run_ts_test run_comprehensive_test run_boundary_test run_demo run_mmap_test