#include <stddef.h>
#include "../include/memory_management.h"
#include <stdint.h>
#include <stdio.h>

// 定义一个内存区块
char memory[2000];

// 使用头文件中定义的block_t类型
block_t *freelist;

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
    
    freelist = (void *)memory; // 将内存区块的起始地址赋值给freelist
    // 设置区块大小，只减去头部的大小
    freelist->size = sizeof(memory) - sizeof(block_t);
    freelist->free = 1; // 标记为未使用
    freelist->next = NULL; // 下一个区块为空
    freelist->prev = NULL; // 上一个区块为空
    
    // 将初始区块添加到对应的分离空闲链表
    add_to_free_list(freelist);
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
    
    if (freelist == NULL) {
        initialize_memory_pool(); // 如果内存池未初始化，则初始化
    }
    
    // 从对应大小类的空闲链表开始查找
    int index = get_free_list_index(needsize);
    
    // 遍历所有合适的大小类，从当前大小类开始
    for (int i = index; i < NUM_FREE_LISTS; i++) {
        current = free_lists[i];
        
        // 在当前大小类的空闲链表中查找合适的区块
        while (current != NULL) {
            if (current->free == 1 && current->size >= needsize) {
                // 从分离空闲链表中移除找到的区块
                remove_from_free_list(current);
                
                // 将区块标记为已使用
                current->free = 0;
                result = (void*)((char*)current + sizeof(block_t)); // 将结果指针指向区块数据部分
                
                // 如果找到一个比所需大小大的区块，并且剩余空间足够大到可以分割出一个新的区块头部
                if (current->size > (needsize + sizeof(block_t))) {
                    split_block(current, needsize); // 分割区块
                }
                
                return result;
            }
            current = current->next;
        }
    }
    
    return NULL; // 没有足够的内存或找到合适的区块，返回相应结果
}

// split_block函数：分割内存块
void split_block(block_t *fitting_slot, size_t needsize) // 指向找到的足够大的空闲内存块的指针
{
    if (fitting_slot == NULL || needsize == 0) {
        return; // 参数验证
    }
    
    // 计算新区块的起始地址：当前区块起始地址 + 当前区块头部大小 + 需求大小
    block_t *new = (block_t*)((char*)fitting_slot + sizeof(block_t) + needsize);
    new->size = fitting_slot->size - needsize - sizeof(block_t); // 设置新区块的大小
    new->free = 1; // 标记为未使用
    
    // 调整原区块的大小
    fitting_slot->size = needsize;
    fitting_slot->free = 0;
    
    // 将新区块添加到对应的分离空闲链表
    add_to_free_list(new);
}

// merge函数：合并相邻的空闲区块
void merge()
{
    if (freelist == NULL) {
        return; // 内存池未初始化
    }
    
    // 遍历整个内存池，检查相邻的空闲块
    block_t *current = (block_t *)memory;
    block_t *next_block = NULL;
    
    while ((void*)current < (void*)(memory + sizeof(memory))) {
        // 计算下一个块的地址
        void *next_addr = (void*)((char*)current + sizeof(block_t) + current->size);
        
        // 如果下一个块的地址超出内存池范围，说明已经到了最后一个块
        if (next_addr >= (void*)(memory + sizeof(memory))) {
            break;
        }
        
        next_block = (block_t*)next_addr;
        
        // 如果当前块和下一个块都是空闲的，进行合并
        if (current->free == 1 && next_block->free == 1) {
            // 从分离空闲链表中移除两个块
            remove_from_free_list(current);
            remove_from_free_list(next_block);
            
            // 合并两个块
            current->size += (next_block->size + sizeof(block_t));
            
            // 将合并后的块添加到对应的分离空闲链表
            add_to_free_list(current);
        } else {
            // 否则移动到下一个块
            current = next_block;
        }
    }
}

// _free()函数实现
void _free(void* ptr)
{
    if (ptr == NULL) {
        return;  // 检查空指针
    }
    
    if ((void*)memory <= ptr && ptr <= (void*)(memory + sizeof(memory))) // 检查指针是否在内存池范围内
    {
        // 计算区块头部指针
        block_t* current = (block_t*)((char*)ptr - sizeof(block_t)); 
        
        // 验证计算出的区块头部是否在内存池范围内
        if ((void*)memory <= (void*)current && (void*)current < (void*)ptr) {
            // 标记为未使用
            current->free = 1;
            
            // 将区块添加到对应的分离空闲链表
            add_to_free_list(current);
            
            // 合并相邻的空闲区块
            merge();
        }
    }
    // 如果指针无效，直接返回，不做任何操作
}

// print_heap()函数实现：用于打印堆内存状态
void print_heap() {
    printf("============HEAP STATUS=============\n");
    void* cur_block = memory; // 内存池起始地址
    int index = 0;
    
    // 遍历内存池中的所有区块
    while (cur_block < (void*)(memory + sizeof(memory))) {
        block_t* cur_block_ptr = (block_t*)cur_block;
        
        // 计算下一个区块的地址
        void* next_block = (void*)((char*)cur_block + sizeof(block_t) + cur_block_ptr->size);
        
        // 打印当前区块信息（严格按照助教要求的格式）
        printf("Block%d: addr=%p | size: %zu | is_available: %d | next=%p\n", 
               index++, 
               (void*)cur_block_ptr, 
               cur_block_ptr->size + sizeof(block_t), // 显示总大小（包括元数据）
               cur_block_ptr->free,
               next_block);
        
        // 移动到下一个区块
        cur_block = next_block;
    }
    printf("====================================\n");
}