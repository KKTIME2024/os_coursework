#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h> // 包含sbrk函数的声明
#include <sys/mman.h> // 包含mmap函数的声明
#include "../include/memory_management.h"

// 全局变量
block_t *freelist = NULL; // 内存池起始地址

// 分离空闲链表实现
// 定义大小类的数量和每个大小类的范围
#define NUM_FREE_LISTS 10
block_t *free_lists[NUM_FREE_LISTS] = {NULL}; // 初始化为NULL

// 计算大小类索引
int get_free_list_index(size_t size) {
    if (size <= 64) return 0;
    if (size <= 128) return 1;
    if (size <= 256) return 2;
    if (size <= 512) return 3;
    if (size <= 1024) return 4;
    if (size <= 2048) return 5;
    if (size <= 4096) return 6;
    if (size <= 8192) return 7;
    if (size <= 16384) return 8;
    return 9; // 大于16384字节
}

// 获取边界标签指针
boundary_tag* get_boundary_tag(block_t *block) {
    return (boundary_tag*)((char*)block + block->size - sizeof(boundary_tag));
}

// 更新块的边界标签
void update_boundary_tag(block_t *block) {
    boundary_tag *tag = get_boundary_tag(block);
    tag->size = block->size;
    tag->free = block->free;
}

// 从全局空闲链表将区块添加到对应的分离空闲链表
void add_to_free_list(block_t *block) {
    if (block == NULL || block->free != 1) return;
    
    int index = get_free_list_index(block->size);
    
    // 将区块添加到对应大小类的空闲链表的头部
    block->next = free_lists[index];
    if (free_lists[index] != NULL) {
        free_lists[index]->prev = block;
    }
    block->prev = NULL;
    free_lists[index] = block;
}

// 从分离空闲链表中移除区块
void remove_from_free_list(block_t *block) {
    if (block == NULL) return;
    
    int index = get_free_list_index(block->size);
    
    // 移除区块
    if (block->prev != NULL) {
        block->prev->next = block->next;
    } else {
        // 这是链表的第一个元素
        free_lists[index] = block->next;
    }
    
    if (block->next != NULL) {
        block->next->prev = block->prev;
    }
    
    block->next = NULL;
    block->prev = NULL;
}

// 初始化内存池
void initialize_memory_pool()
{
    if (freelist != NULL) {
        return; // 内存池已经初始化
    }
    
    // 初始化所有分离空闲链表
    for (int i = 0; i < NUM_FREE_LISTS; i++) {
        free_lists[i] = NULL;
    }
    
    // 使用mmap分配初始内存池（2000字节）
    void *mem = mmap(NULL, 2000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mem == MAP_FAILED) {
        perror("mmap failed");
        return;
    }
    
    freelist = (block_t *)mem;
    // 设置区块大小（包括元数据）
    freelist->size = 2000;
    freelist->free = 1;
    freelist->next = NULL;
    freelist->prev = NULL;
    
    // 更新边界标签
    update_boundary_tag(freelist);
    
    // 将初始区块添加到对应的分离空闲链表
    add_to_free_list(freelist);
}

// 扩展内存池函数
block_t* expand_memory_pool(size_t needed_size) {
    // 计算需要分配的内存大小（至少为needed_size + 2 * sizeof(block_t)以确保有足够的空间）
    // 向上取整到页面大小的倍数（通常为4096字节）
    size_t page_size = 4096;
    size_t alloc_size = ((needed_size + 2 * sizeof(block_t) + sizeof(boundary_tag) + page_size - 1) / page_size) * page_size;
    
    // 使用mmap分配新内存
    void *mem = mmap(NULL, alloc_size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mem == MAP_FAILED) {
        perror("mmap failed");
        return NULL;
    }
    
    // 创建新的块
    block_t *new_block = (block_t *)mem;
    new_block->size = alloc_size;
    new_block->free = 1;
    new_block->next = NULL;
    new_block->prev = NULL;
    
    // 更新边界标签
    update_boundary_tag(new_block);
    
    // 将新块添加到空闲链表
    add_to_free_list(new_block);
    
    return new_block;
}

// _malloc()函数实现 - 使用分离空闲链表（快速适应算法）
void *_malloc(size_t needsize)
{
    block_t *current; // 定义当前区块的指针
    void *result = NULL; // 储存结果指针
    
    if (needsize == 0) {
        return NULL; // 处理零大小请求
    }
    
    // 确保分配的内存是8字节对齐的
    needsize = (needsize + 7) & ~7;
    
    // 计算包含元数据的总大小
    size_t total_size = needsize + sizeof(block_t) + sizeof(boundary_tag);
    
    if (freelist == NULL) {
        initialize_memory_pool(); // 如果内存池未初始化，则初始化
    }
    
    // 从对应大小类的空闲链表开始查找
    int index = get_free_list_index(total_size);
    
    // 遍历所有合适的大小类，从当前大小类开始
    for (int i = index; i < NUM_FREE_LISTS; i++) {
        current = free_lists[i];
        
        // 在当前大小类的空闲链表中查找合适的区块
        while (current != NULL) {
            if (current->free == 1 && current->size >= total_size) {
                // 从分离空闲链表中移除找到的区块
                remove_from_free_list(current);
                
                // 将区块标记为已使用
                current->free = 0;
                result = (void*)((char*)current + sizeof(block_t)); // 将结果指针指向区块数据部分
                
                // 如果找到一个比所需大小大的区块，并且剩余空间足够大到可以分割出一个新的区块头部
                if (current->size > (total_size + sizeof(block_t) + sizeof(boundary_tag))) {
                    split_block(current, needsize); // 分割区块
                }
                
                // 更新边界标签
                update_boundary_tag(current);
                
                return result;
            }
            current = current->next;
        }
    }
    
    // 如果没有找到合适的区块，扩展内存池
    block_t *new_block = expand_memory_pool(total_size);
    if (new_block != NULL) {
        // 重新尝试分配
        return _malloc(needsize);
    }
    
    return NULL; // 没有足够的内存或找到合适的区块，返回相应结果
}

// split_block函数：分割内存块
void split_block(block_t *fitting_slot, size_t needsize) // 指向找到的足够大的空闲内存块的指针
{
    if (fitting_slot == NULL || needsize == 0) {
        return; // 参数验证
    }
    
    // 计算原块和新块的总大小
    size_t new_size = fitting_slot->size - (needsize + sizeof(block_t) + sizeof(boundary_tag));
    size_t old_size = needsize + sizeof(block_t) + sizeof(boundary_tag);
    
    // 计算新区块的起始地址：当前区块起始地址 + 原块大小
    block_t *new = (block_t*)((char*)fitting_slot + old_size);
    new->size = new_size;
    new->free = 1;
    new->next = NULL;
    new->prev = NULL;
    
    // 调整原区块的大小
    fitting_slot->size = old_size;
    fitting_slot->free = 0;
    
    // 更新两个块的边界标签
    update_boundary_tag(fitting_slot);
    update_boundary_tag(new);
    
    // 将新区块添加到对应的分离空闲链表
    add_to_free_list(new);
}

// 获取下一个块的指针
block_t* get_next_block(block_t *current) {
    return (block_t*)((char*)current + current->size);
}

// 获取前一个块的指针
block_t* get_prev_block(block_t *current) {
    if (current == freelist) {
        return NULL; // 这是第一个块
    }
    
    // 从前一个块的边界标签获取其大小
    boundary_tag *prev_tag = (boundary_tag*)((char*)current - sizeof(boundary_tag));
    return (block_t*)((char*)current - prev_tag->size);
}

// 尝试将大内存块返回给操作系统
void try_return_to_os(block_t *block) {
    // 只有当块足够大时才返回给操作系统
    size_t page_size = 4096;
    if (block->size < page_size) {
        return;
    }
    
    // 从空闲链表中移除该块
    remove_from_free_list(block);
    
    // 使用munmap释放内存
    if (munmap(block, block->size) == -1) {
        perror("munmap failed to release memory");
        // 如果释放失败，重新添加回空闲链表
        add_to_free_list(block);
        return;
    }
    
    printf("✓ Successfully returned %zu bytes to OS\n", block->size);
}

// merge函数：合并相邻的空闲区块
// 注意：对于mmap实现，我们不再尝试合并相邻块，因为每个块都是独立分配的
void merge()
{
    return; // 对于mmap实现，合并功能暂不支持
}

// _free()函数实现
void _free(void* ptr)
{
    if (ptr == NULL) {
        return;  // 检查空指针
    }
    
    // 计算区块头部指针
    block_t* current = (block_t*)((char*)ptr - sizeof(block_t)); 
    
    // 检查块是否已经被释放
    if (current->free == 1) {
        fprintf(stderr, "Error: Double free detected!\n");
        return;
    }
    
    // 标记为未使用
    current->free = 1;
    
    // 更新边界标签
    update_boundary_tag(current);
    
    // 将区块添加到对应的分离空闲链表
    add_to_free_list(current);
    
    // 合并相邻的空闲区块
    merge();
    
    // 注意：暂时不调用try_return_to_os，因为它可能导致段错误
    // 我们需要先修复munmap的使用方式
    // try_return_to_os(current);
}

// print_heap()函数实现：用于打印堆内存状态
void print_heap() {
    printf("Heap structure:\n");
    printf("Heap starts at: %p\n", freelist);
    
    if (freelist == NULL) {
        printf("Memory pool not initialized!\n");
        return;
    }
    
    printf("\nFree lists:\n");
    for (int i = 0; i < NUM_FREE_LISTS; i++) {
        if (free_lists[i] != NULL) {
            printf("Free list %d:\n", i);
            block_t *current = free_lists[i];
            int block_count = 0;
            while (current != NULL) {
                printf("  Block %d:\n", ++block_count);
                printf("    Address: %p\n", current);
                printf("    Total size (including metadata): %zu bytes\n", current->size);
                printf("    User size: %zu bytes\n", current->size - sizeof(block_t) - sizeof(boundary_tag));
                printf("    Free: %s\n", current->free ? "Yes" : "No");
                
                // 打印边界标签信息
                boundary_tag *tag = get_boundary_tag(current);
                printf("    Boundary tag at: %p, size: %zu, free: %s\n", 
                       tag, tag->size, tag->free ? "Yes" : "No");
                
                current = current->next;
            }
        }
    }
}