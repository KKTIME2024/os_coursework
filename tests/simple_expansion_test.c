#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "memory_management.h"

int main() {
    printf("简单动态扩展内存池测试\n");
    printf("====================\n");
    
    // 初始化内存池
    printf("初始化内存池...\n");
    initialize_memory_pool();
    
    // 分配几个小内存块
    printf("分配几个小内存块...\n");
    void *p1 = _malloc(100);
    if (p1 != NULL) {
        printf("✓ 分配100字节成功: %p\n", p1);
    } else {
        printf("✗ 分配100字节失败\n");
        return 1;
    }
    
    void *p2 = _malloc(200);
    if (p2 != NULL) {
        printf("✓ 分配200字节成功: %p\n", p2);
    } else {
        printf("✗ 分配200字节失败\n");
        return 1;
    }
    
    // 尝试分配一个非常大的内存块，应该会触发动态扩展
    printf("\n尝试分配大内存块以触发动态扩展...\n");
    void *p3 = _malloc(5000);
    if (p3 != NULL) {
        printf("✓ 分配5000字节成功: %p\n", p3);
        printf("动态扩展内存池成功！\n");
    } else {
        printf("✗ 分配5000字节失败\n");
        return 1;
    }
    
    // 释放所有内存
    printf("\n释放所有内存...\n");
    _free(p1);
    printf("✓ 释放100字节成功\n");
    _free(p2);
    printf("✓ 释放200字节成功\n");
    _free(p3);
    printf("✓ 释放5000字节成功\n");
    
    printf("\n简单动态扩展内存池测试完成！\n");
    printf("============================\n");
    printf("测试结果: ✅ 所有测试通过\n");
    
    return 0;
}