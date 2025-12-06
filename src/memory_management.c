#include <stddef.h>
#include "../include/memory_management.h"
#include <stdint.h>
#include <stdio.h>

// 引入sbrk系统调用
#include <unistd.h>

// 全局变量
block_t *freelist = NULL; // 内存池起始地址

// 分离空闲链表实现
// 定义大小类的数量和每个大小类的范围
#define NUM_FREE_LISTS 10
block_t *free_lists[NUM_FREE_LISTS];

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

// initialize_memory_pool函数：初始化内存池
void initialize_memory_pool()
{
    if (freelist != NULL) {
        return; // 内存池已经初始化
    }
    
    // 初始化所有分离空闲链表
    for (int i = 0; i < NUM_FREE_LISTS; i++) {
        free_lists[i] = NULL;
    }
    
    // 使用sbrk()分配初始内存池（2000字节）
    void *mem = sbrk(2000);
    if (mem == (void *)-1) {
        perror("sbrk failed");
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
    
    // 使用sbrk()分配新内存
    void *mem = sbrk(alloc_size);
    if (mem == (void *)-1) {
        perror("sbrk failed");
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
    // 只有当块是最后一个块且足够大时才返回给操作系统
    if (block->next != NULL) {
        return; // 不是最后一个块
    }
    
    // 检查是否是最后一个块（通过sbrk(0)获取当前堆顶）
    void *heap_end = sbrk(0);
    if ((char*)block + block->size != (char*)heap_end) {
        return; // 不是最后一个块
    }
    
    // 只有当块大小大于等于页面大小时才返回
    size_t page_size = 4096;
    if (block->size < page_size) {
        return;
    }
    
    // 从空闲链表中移除该块
    remove_from_free_list(block);
    
    // 计算需要释放的大小（向上取整到页面大小）
    size_t release_size = (block->size / page_size) * page_size;
    
    // 使用sbrk(-release_size)释放内存
    if (sbrk(-release_size) == (void *)-1) {
        perror("sbrk failed to release memory");
        // 如果释放失败，重新添加回空闲链表
        add_to_free_list(block);
    }
}

// merge函数：合并相邻的空闲区块
void merge()
{
    if (freelist == NULL) {
        return; // 内存池未初始化
    }
    
    // 遍历所有大小类的空闲链表
    for (int i = 0; i < NUM_FREE_LISTS; i++) {
        block_t *current = free_lists[i];
        
        while (current != NULL) {
            block_t *next = current->next;
            
            // 检查下一个块
            block_t *next_block = get_next_block(current);
            boundary_tag *next_tag = get_boundary_tag(current);
            
            // 检查下一个块是否在内存池中且空闲
            if ((void*)next_block != sbrk(0) && next_tag->free == 1) {
                // 从空闲链表中移除两个块
                remove_from_free_list(current);
                remove_from_free_list(next_block);
                
                // 合并两个块
                current->size += next_block->size;
                
                // 更新边界标签
                update_boundary_tag(current);
                
                // 将合并后的块添加到对应的分离空闲链表
                add_to_free_list(current);
                
                // 继续检查当前块是否可以与下一个块合并
                continue;
            }
            
            // 检查前一个块
            block_t *prev_block = get_prev_block(current);
            if (prev_block != NULL && prev_block->free == 1) {
                // 从空闲链表中移除两个块
                remove_from_free_list(prev_block);
                remove_from_free_list(current);
                
                // 合并两个块
                prev_block->size += current->size;
                
                // 更新边界标签
                update_boundary_tag(prev_block);
                
                // 将合并后的块添加到对应的分离空闲链表
                add_to_free_list(prev_block);
                
                // 当前块已经被合并，移动到下一个块
                current = next;
                continue;
            }
            
            current = next;
        }
    }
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
    
    // 尝试将大内存块返回给操作系统
    try_return_to_os(current);
}

// print_heap()函数实现：用于打印堆内存状态
void print_heap() {
    printf("Heap structure:\n");
    printf("Heap starts at: %p\n", freelist);
    printf("Current heap end: %p\n", sbrk(0));
    
    if (freelist == NULL) {
        printf("Memory pool not initialized!\n");
        return;
    }
    
    // 遍历整个堆，打印每个块的信息
    block_t *current = freelist;
    int block_count = 0;
    void *heap_end = sbrk(0);
    
    while ((void*)current < heap_end) {
        printf("Block %d:\n", ++block_count);
        printf("  Address: %p\n", current);
        printf("  Total size (including metadata): %zu bytes\n", current->size);
        printf("  User size: %zu bytes\n", current->size - sizeof(block_t) - sizeof(boundary_tag));
        printf("  Free: %s\n", current->free ? "Yes" : "No");
        
        // 打印边界标签信息
        boundary_tag *tag = get_boundary_tag(current);
        printf("  Boundary tag at: %p, size: %zu, free: %s\n", 
               tag, tag->size, tag->free ? "Yes" : "No");
        
        // 计算下一个块的地址
        void *next_addr = (void*)((char*)current + current->size);
        
        // 如果下一个块的地址超出堆范围，说明已经到了最后一个块
        if (next_addr >= heap_end) {
            break;
        }
        
        current = (block_t*)next_addr;
    }
    
    printf("\nFree lists:\n");
    for (int i = 0; i < NUM_FREE_LISTS; i++) {
        if (free_lists[i] != NULL) {
            printf("Free list %d:\n", i);
            block_t *current = free_lists[i];
            while (current != NULL) {
                printf("  Block at %p, size %zu bytes\n", current, current->size);
                current = current->next;
            }
        }
    }
}