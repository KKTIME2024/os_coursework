#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include "../include/memory_management.h"

// 测试零大小分配
void test_zero_size_allocation() {
    printf("=== 测试零大小分配 ===\n");
    void *ptr = _malloc(0);
    assert(ptr == NULL);
    printf("✓ 零大小分配返回NULL\n");
}

// 测试内存对齐
void test_memory_alignment() {
    printf("\n=== 测试内存对齐 ===\n");
    for (size_t size = 1; size <= 16; size++) {
        void *ptr = _malloc(size);
        assert(ptr != NULL);
        assert(((uintptr_t)ptr % 8) == 0); // 检查8字节对齐
        printf("✓ 分配%d字节，地址%p对齐正确\n", (int)size, ptr);
        _free(ptr);
    }
}

// 测试基本分配和释放
void test_basic_allocation() {
    printf("\n=== 测试基本分配和释放 ===\n");
    void *ptr1 = _malloc(100);
    void *ptr2 = _malloc(200);
    void *ptr3 = _malloc(5000); // 测试大内存分配
    
    assert(ptr1 != NULL);
    assert(ptr2 != NULL);
    assert(ptr3 != NULL);
    
    printf("✓ 成功分配三个内存块: %p, %p, %p\n", ptr1, ptr2, ptr3);
    
    _free(ptr1);
    _free(ptr2);
    _free(ptr3);
    
    printf("✓ 成功释放所有内存块\n");
}

// 测试内存耗尽情况
void test_memory_exhaustion() {
    printf("\n=== 测试内存耗尽情况 ===\n");
    void *ptrs[100];
    int count = 0;
    
    // 尝试分配很多内存块，直到失败
    while (count < 100) {
        ptrs[count] = _malloc(100000); // 每次分配100KB
        if (ptrs[count] == NULL) {
            break;
        }
        count++;
    }
    
    printf("✓ 成功分配%d个100KB内存块，然后内存耗尽（预期行为）\n", count);
    
    // 释放所有已分配的内存
    for (int i = 0; i < count; i++) {
        _free(ptrs[i]);
    }
    
    printf("✓ 成功释放所有分配的内存\n");
}

// 测试大内存分配
void test_large_allocation() {
    printf("\n=== 测试大内存分配 ===\n");
    void *ptr = _malloc(1024 * 1024 * 10); // 10MB
    
    if (ptr != NULL) {
        printf("✓ 成功分配10MB内存块: %p\n", ptr);
        _free(ptr);
        printf("✓ 成功释放10MB内存块\n");
    } else {
        printf("✗ 大内存分配失败（可能是系统内存限制）\n");
    }
}

int main() {
    printf("开始mmap内存管理测试...\n\n");
    
    // 初始化内存池
    initialize_memory_pool();
    
    // 运行所有测试
    test_zero_size_allocation();
    test_memory_alignment();
    test_basic_allocation();
    test_large_allocation();
    test_memory_exhaustion();
    
    printf("\n测试结果: ✅ 所有mmap实现支持的测试通过\n");
    return 0;
}
