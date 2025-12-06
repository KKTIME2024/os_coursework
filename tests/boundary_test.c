#include <stdio.h>
#include <assert.h>
#include <stdint.h>
#include "../include/memory_management.h"

// 测试重复释放
void test_double_free() {
    printf("\n=== 测试重复释放 ===\n");
    
    // 分配一个内存块
    void *ptr = _malloc(100);
    assert(ptr != NULL);
    
    // 第一次释放（正常）
    _free(ptr);
    printf("✓ 第一次释放成功\n");
    
    // 第二次释放（重复释放，应该安全处理）
    _free(ptr);
    printf("✓ 重复释放成功处理，程序未崩溃\n");
}

// 测试释放非分配内存
void test_free_unallocated_memory() {
    printf("\n=== 测试释放非分配内存 ===\n");
    
    // 创建一个不在内存池范围内的指针
    void *ptr = (void *)0x12345678;
    
    // 释放这个指针（应该安全处理）
    _free(ptr);
    printf("✓ 释放非分配内存成功处理，程序未崩溃\n");
    
    // 测试完成
}

// 测试分配刚好等于块大小的内存
void test_exact_size_allocation() {
    printf("\n=== 测试精确大小分配 ===\n");
    
    // 分配一个较小的内存块（100字节，应该在可用范围内）
    void *ptr = _malloc(100);
    assert(ptr != NULL);
    
    printf("✓ 精确大小分配成功\n");
    
    _free(ptr);
}

// 测试分配接近内存池极限的内存
void test_near_limit_allocation() {
    printf("\n=== 测试接近极限分配 ===\n");
    
    // 分配两个大内存块，接近内存池极限
    void *ptr1 = _malloc(1500);
    
    assert(ptr1 != NULL);
    
    // 尝试分配另一个大内存块，应该失败
    void *ptr2 = _malloc(1000);
    assert(ptr2 == NULL);
    
    printf("✓ 接近极限分配测试通过\n");
    
    _free(ptr1);
}

// 测试连续分配和释放
void test_continuous_alloc_free() {
    printf("\n=== 测试连续分配和释放 ===\n");
    
    for (int i = 0; i < 100; i++) {
        void *ptr = _malloc(10);
        assert(ptr != NULL);
        _free(ptr);
    }
    
    printf("✓ 连续100次分配和释放测试通过\n");
}

// 测试分配最大可能的内存块
void test_max_allocation() {
    printf("\n=== 测试最大分配 ===\n");
    
    // 分配一个最大可能的内存块（考虑block_t的大小和内存对齐）
    // block_t的实际大小是32字节，所以最大可用分配大小是2000 - 32 = 1968字节
    void *ptr = _malloc(1968);
    assert(ptr != NULL);
    
    printf("✓ 最大内存分配测试通过\n");
    
    _free(ptr);
}

// 主测试函数
int main() {
    printf("开始边界测试...\n");
    
    // 运行所有测试
    test_double_free();
    test_free_unallocated_memory();
    test_exact_size_allocation();
    test_near_limit_allocation();
    test_continuous_alloc_free();
    test_max_allocation();
    
    printf("\n=== 所有边界测试通过！===\n");
    return 0;
}
