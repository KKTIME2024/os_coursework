#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/memory_management.h"

// 测试将内存返回给操作系统的功能
int main() {
    printf("=== 测试内存返回操作系统功能 ===\n");
    
    // 分配一个足够大的内存块（超过一个页面大小4096字节）
    printf("分配一个大内存块（5000字节）...\n");
    void *ptr = _malloc(5000);
    if (ptr == NULL) {
        printf("内存分配失败！\n");
        return 1;
    }
    printf("成功分配内存，指针地址：%p\n", ptr);
    
    // 使用这块内存，确保它被正确分配
    memset(ptr, 0xAA, 5000);
    printf("内存初始化完成\n");
    
    // 释放这块内存，应该触发try_return_to_os函数
    printf("释放大内存块...\n");
    _free(ptr);
    printf("内存释放完成\n");
    
    // 再次分配一个小内存块，确保内存分配器仍然正常工作
    printf("\n测试内存分配器是否仍然正常工作：\n");
    void *ptr2 = _malloc(100);
    if (ptr2 == NULL) {
        printf("内存分配失败！\n");
        return 1;
    }
    printf("成功分配小内存块，指针地址：%p\n", ptr2);
    
    // 释放小内存块
    _free(ptr2);
    printf("小内存块释放完成\n");
    
    printf("\n=== 测试完成！ ===\n");
    return 0;
}
