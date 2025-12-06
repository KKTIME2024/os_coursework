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
    // 分配两个较大的内存块
    void *ptr1 = _malloc(800);
    void *ptr2 = _malloc(800);
    
    assert(ptr1 != NULL);
    assert(ptr2 != NULL);
    
    // 打印块地址用于调试
    printf("分配的第一个块地址: %p\n", ptr1);
    printf("分配的第二个块地址: %p\n", ptr2);
    
    // 释放两个块
    _free(ptr1);
    _free(ptr2);
    
    // 现在应该能分配一个大内存块（两个块合并后）
    void *ptr3 = _malloc(1500);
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
    
    printf("\n=== 所有测试通过！===\n");
    return 0;
}
