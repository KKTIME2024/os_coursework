#include <stddef.h>
#include "memory_management.h"
#include <stdint.h>
#include <stdio.h>

// 定义一个内存区块
char memory[2000];

// 使用头文件中定义的block_t类型
block_t *freelist;

// initialize_memory_pool函数：初始化内存池
void initialize_memory_pool()
{
    if (freelist != NULL) {
        return; // 内存池已经初始化
    }
    
    freelist = (void *)memory; // 将内存区块的起始地址赋值给freelist
    freelist->size = sizeof(memory) - sizeof(block_t); // 设置区块大小
    freelist->free = 1; // 标记为未使用
    freelist->next = NULL; // 下一个区块为空
}

// _malloc()函数实现 - 使用最佳适应算法
void *_malloc(size_t needsize)
{
    block_t *current; // 定义当前区块的指针
    block_t *best_fit = NULL; // 最佳匹配区块
    void *result = NULL; // 储存结果指针
    
    if (needsize == 0) {
        return NULL; // 处理零大小请求
    }
    
    // 确保分配的内存是8字节对齐的
    needsize = (needsize + 7) & ~7;
    
    if (freelist == NULL) {
        initialize_memory_pool(); // 如果内存池未初始化，则初始化
    }
    
    current = freelist; // 将当前区块指针指向内存池的起始位置
    
    // 遍历区块链表，寻找最合适的区块（最佳适应算法）
    while (current != NULL)
    {
        if (current->free == 1 && current->size >= needsize)
        {
            // 如果是第一个合适的区块，或者当前区块比之前找到的更合适
            if (best_fit == NULL || current->size < best_fit->size)
            {
                best_fit = current;
            }
        }
        current = current->next;
    }
    
    // 如果找到合适的区块
    if (best_fit != NULL)
    {
        // 无论是否分割，都将区块标记为已使用并返回指针
        best_fit->free = 0; // 标记为已使用
        result = (void*)((char*)best_fit + sizeof(block_t)); // 将结果指针指向区块数据部分
        
        // 如果找到一个比所需大小大的区块，并且剩余空间足够大到可以分割出一个新的区块头部
        if (best_fit->size > (needsize + sizeof(block_t)))
        {
            split_block(best_fit, needsize); // 分割区块
        }
    }
    
    return result; // 没有足够的内存或找到合适的区块，返回相应结果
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
    new->next = fitting_slot->next; // 将新区块的下一个指针指向原区块的下一个区块
    fitting_slot->size = needsize; // 调整原区块的大小
    fitting_slot->free = 0; // 标记为已使用
    fitting_slot->next = new; // 将原区块的下一个指针指向新区块
}

// merge函数：合并相邻的空闲区块
void merge()
{
    if (freelist == NULL) {
        return; // 内存池未初始化
    }
    
    block_t *current = freelist; // 将当前区块指针指向内存池的起始位置
    
    while (current != NULL && current->next != NULL) // 遍历区块链表
    {
        if (current->free == 1 && current->next->free == 1) // 如果当前区块和下一个区块都未使用
        {
            current->size += (current->next->size) + sizeof(block_t); // 合并区块
            current->next = current->next->next; // 调整下一个指针
        }
        else
        {
            current = current->next; // 移动到下一个区块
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
            current->free = 1; // 标记为未使用
            merge(); // 合并相邻的空闲区块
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