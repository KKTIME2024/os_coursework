#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../src/memory_management.h"

void test_memory_management() {
    printf("Testing memory management...\n");
    
    // 测试分配
    void *ptr1 = MyMalloc(100);
    printf("Allocated 100 bytes at %p\n", ptr1);
    assert(ptr1 != NULL);
    
    void *ptr2 = MyMalloc(200);
    printf("Allocated 200 bytes at %p\n", ptr2);
    assert(ptr2 != NULL);
    
    // 测试释放
    MyFree(ptr1);
    printf("Freed first block\n");
    
    MyFree(ptr2);
    printf("Freed second block\n");
    
    // 测试合并
    void *ptr3 = MyMalloc(300);  // 应该能分配到合并后的大块
    printf("Allocated 300 bytes at %p\n", ptr3);
    assert(ptr3 != NULL);
    
    MyFree(ptr3);
    printf("All tests passed!\n");
}

int main() {
    test_memory_management();
    return 0;
}
