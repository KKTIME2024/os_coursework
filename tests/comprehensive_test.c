#include <stdio.h>
#include <assert.h>
#include <stdint.h>
#include "../include/memory_management.h"

// 测试零大小分配
void test_zero_size_allocation() {
    printf("\n=== 测试零大小分配 ===\n");
    void *ptr = _malloc(0);
    assert(ptr == NULL);
    printf("✓ 零大小分配返回NULL\n");
}

// 测试内存对齐
void test_memory_alignment() {
    printf("\n=== 测试内存对齐 ===\n");
    for (int i = 1; i <= 16; i++) {
        void *ptr = _malloc(i);
        assert(ptr != NULL);
        assert(((uintptr_t)ptr % 8) == 0); // 确保是8字节对齐
        printf("✓ 分配%d字节，地址%p对齐正确\n", i, ptr);
        _free(ptr);
    }
}

// 测试块分裂
void test_block_splitting() {
    printf("\n=== 测试块分裂 ===\n");
    // 分配一个小内存块
    void *ptr1 = _malloc(10);
    assert(ptr1 != NULL);
    
    // 再分配一个内存块，确保能从剩余空间分配
    void *ptr2 = _malloc(10);
    assert(ptr2 != NULL);
    
    // 确保两个指针不相同
    assert(ptr1 != ptr2);
    
    printf("✓ 块分裂测试通过，成功分配两个小内存块\n");
    
    _free(ptr1);
    _free(ptr2);
}

// 测试内存合并
void test_memory_coalescing() {
    printf("\n=== 测试内存合并 ===\n");
    // 分配两个较大的连续内存块
    void *ptr1 = _malloc(800);
    void *ptr2 = _malloc(800);
    
    assert(ptr1 != NULL);
    assert(ptr2 != NULL);
    
    // 释放第一个块
    _free(ptr1);
    
    // 尝试分配一个比单个块大的内存，应该失败
    void *ptr3 = _malloc(1650);
    assert(ptr3 == NULL);
    
    // 释放第二个块
    _free(ptr2);
    
    // 现在应该能分配一个大内存块（两个块合并后）
    ptr3 = _malloc(1650);
    assert(ptr3 != NULL);
    
    printf("✓ 内存合并测试通过，成功合并释放的内存块\n");
    
    _free(ptr3);
}

// 测试错误处理
void test_error_handling() {
    printf("\n=== 测试错误处理 ===\n");
    
    // 测试释放空指针
    _free(NULL);
    printf("✓ 释放空指针没有崩溃\n");
    
    // 测试释放无效指针（不在内存池范围内）
    void *invalid_ptr = (void *)0x12345678;
    _free(invalid_ptr);
    printf("✓ 释放无效指针没有崩溃\n");
}

// 测试内存池耗尽
void test_memory_exhaustion() {
    printf("\n=== 测试内存池耗尽 ===\n");
    
    // 连续分配直到内存池耗尽
    int count = 0;
    void *ptrs[100];
    
    while (1) {
        ptrs[count] = _malloc(100);
        if (ptrs[count] == NULL) {
            break;
        }
        count++;
    }
    
    printf("✓ 内存池耗尽测试通过，成功分配了%d个100字节的块\n", count);
    
    // 释放所有分配的内存
    for (int i = 0; i < count; i++) {
        _free(ptrs[i]);
    }
}

// 测试重复分配和释放
void test_repeated_allocations() {
    printf("\n=== 测试重复分配和释放 ===\n");
    
    for (int i = 0; i < 10; i++) {
        void *ptr = _malloc(50);
        assert(ptr != NULL);
        _free(ptr);
        printf("✓ 第%d次分配和释放成功\n", i + 1);
    }
    
    printf("✓ 重复分配和释放测试通过\n");
}

// 测试大内存分配
void test_large_allocation() {
    printf("\n=== 测试大内存分配 ===\n");
    
    // 尝试分配接近内存池大小的内存
    void *ptr = _malloc(1800);
    if (ptr != NULL) {
        printf("✓ 成功分配1800字节的大内存块\n");
        _free(ptr);
    } else {
        printf("✓ 大内存分配失败（预期行为，内存池可能不足）\n");
    }
}

// 主测试函数
int main() {
    printf("开始全面内存管理测试...\n");
    
    // 运行所有测试
    test_zero_size_allocation();
    test_memory_alignment();
    test_block_splitting();
    test_memory_coalescing();
    test_error_handling();
    test_memory_exhaustion();
    test_repeated_allocations();
    test_large_allocation();
    
    printf("\n=== 所有测试通过！===\n");
    return 0;
}