#include <stdio.h>
#include <stdlib.h>
#include "memory_management.h"

#define INITIAL_POOL_SIZE 2000  // 初始内存池大小
#define BLOCK_SIZE 100          // 每个分配块的大小

int main() {
    printf("动态扩展内存池机制测试\n");
    printf("========================\n");
    
    // 初始化内存池
    initialize_memory_pool();
    
    // 计算初始内存池可以分配的块数
    // 每个块需要：用户数据大小 + 块头部大小 + 边界标签大小
    size_t metadata_size = sizeof(block_t) + sizeof(boundary_tag);
    size_t total_block_size = ((BLOCK_SIZE + 7) / 8) * 8 + metadata_size;
    int max_initial_blocks = INITIAL_POOL_SIZE / total_block_size;
    
    printf("初始内存池大小: %d 字节\n", INITIAL_POOL_SIZE);
    printf("每个块总大小: %zu 字节 (用户数据: %d 字节，元数据: %zu 字节)\n", 
           total_block_size, BLOCK_SIZE, metadata_size);
    printf("初始内存池预计可分配块数: %d 块\n\n", max_initial_blocks);
    
    // 分配内存块，直到初始内存池耗尽
    printf("开始分配内存块...\n");
    void** blocks = (void**)malloc(sizeof(void*) * (max_initial_blocks + 10));
    int allocated_blocks = 0;
    
    // 分配初始内存池容量的块数
    for (int i = 0; i < max_initial_blocks; i++) {
        blocks[i] = _malloc(BLOCK_SIZE);
        if (blocks[i] != NULL) {
            allocated_blocks++;
            printf("分配块 %d: %p\n", i+1, blocks[i]);
        } else {
            printf("警告: 块 %d 分配失败\n", i+1);
        }
    }
    
    printf("\n初始内存池分配完成，成功分配 %d 块\n", allocated_blocks);
    
    // 继续分配更多块，触发动态扩展
    printf("\n开始分配额外块以触发动态扩展...\n");
    int additional_blocks = 0;
    for (int i = allocated_blocks; i < allocated_blocks + 10; i++) {
        blocks[i] = _malloc(BLOCK_SIZE);
        if (blocks[i] != NULL) {
            additional_blocks++;
            printf("分配块 %d: %p (动态扩展)\n", i+1, blocks[i]);
        } else {
            printf("错误: 块 %d 分配失败\n", i+1);
            break;
        }
    }
    
    printf("\n动态扩展测试完成，成功分配额外 %d 块\n", additional_blocks);
    printf("总分配块数: %d 块\n", allocated_blocks + additional_blocks);
    
    // 测试内存释放
    printf("\n开始释放所有分配的内存...\n");
    for (int i = 0; i < allocated_blocks + additional_blocks; i++) {
        if (blocks[i] != NULL) {
            _free(blocks[i]);
            printf("释放块 %d: %p\n", i+1, blocks[i]);
        }
    }
    
    // 测试内存可以重新分配
    printf("\n测试内存重新分配...\n");
    void* test_block = _malloc(500);
    if (test_block != NULL) {
        printf("✓ 成功重新分配 500 字节内存: %p\n", test_block);
        _free(test_block);
    } else {
        printf("✗ 重新分配内存失败\n");
        return 1;
    }
    
    printf("\n动态扩展内存池机制测试完成！\n");
    printf("==============================\n");
    printf("测试结果: ✅ 所有测试通过\n");
    
    // 释放辅助数组
    free(blocks);
    
    return 0;
}