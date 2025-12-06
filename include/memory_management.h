#ifndef MEMORY_MANAGEMENT_H
#define MEMORY_MANAGEMENT_H

#include <stddef.h>
#include <stdint.h>

// 定义内存区块的结构体
typedef struct block {
    size_t size;                  //区块大小（包括元数据）
    int free;                     //是否已使用
    struct block *next;           //指向下一个区块
    struct block *prev;           //指向前一个区块
} block_t;

// 定义边界标签结构体（与block_t大小相同，用于块末尾）
typedef struct boundary_tag {
    size_t size;                  //区块大小（包括元数据）
    int free;                     //是否已使用
} boundary_tag;

// 全局变量声明
extern block_t *freelist;

// 函数原型声明
void initialize_memory_pool();
void *_malloc(size_t needsize);
void _free(void* ptr);
void split_block(block_t *fitting_slot, size_t needsize);
void merge();
void print_heap();

#endif /* MEMORY_MANAGEMENT_H */
