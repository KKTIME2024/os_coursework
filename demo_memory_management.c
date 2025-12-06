#include <stdio.h>
#include "src/memory_management.h"

int main() {
    // 初始化内存池
    initialize_memory_pool();
    
    // 打印初始堆状态
    printf("初始堆状态：\n");
    print_heap();
    
    // 分配第一块内存
    printf("\n调用 _malloc(100)\n");
    void* ptr1 = _malloc(100);
    if (ptr1 != NULL) {
        printf("分配成功：%p\n", ptr1);
        print_heap();
    } else {
        printf("分配失败\n");
    }
    
    // 分配第二块内存
    printf("\n调用 _malloc(200)\n");
    void* ptr2 = _malloc(200);
    if (ptr2 != NULL) {
        printf("分配成功：%p\n", ptr2);
        print_heap();
    } else {
        printf("分配失败\n");
    }
    
    // 分配第三块内存
    printf("\n调用 _malloc(150)\n");
    void* ptr3 = _malloc(150);
    if (ptr3 != NULL) {
        printf("分配成功：%p\n", ptr3);
        print_heap();
    } else {
        printf("分配失败\n");
    }
    
    // 释放第一块内存
    printf("\n调用 _free(%p)\n", ptr1);
    _free(ptr1);
    print_heap();
    
    // 释放第二块内存，观察合并
    printf("\n调用 _free(%p)\n", ptr2);
    _free(ptr2);
    print_heap();
    
    // 释放第三块内存，观察更大的合并
    printf("\n调用 _free(%p)\n", ptr3);
    _free(ptr3);
    print_heap();
    
    return 0;
}