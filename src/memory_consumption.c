#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

int main(int argc, char *argv[]) {
    // 检查命令行参数
    if (argc < 2) {
        printf("使用方法: %s <内存大小MB> [运行时间秒]\n", argv[0]);
        return 1;
    }
    
    // 获取内存大小
    int memory_mb = atoi(argv[1]);
    if (memory_mb <= 0) {
        printf("错误: 内存大小必须大于0\n");
        return 1;
    }
    
    // 获取运行时间（可选）
    int run_time = 0;
    if (argc >= 3) {
        run_time = atoi(argv[2]);
    }
    
    // 显示信息
    printf("程序开始运行\n");
    printf("分配内存大小: %d MB\n", memory_mb);
    printf("运行时间: %s\n", run_time > 0 ? "有限时间" : "无限时间");
    printf("进程ID: %d\n", getpid());
    printf("\n请打开另一个终端，使用以下命令监控内存:\n");
    printf("free -m        # 查看当前内存使用\n");
    printf("或\n");
    printf("vmstat 2       # 每2秒刷新一次内存状态\n");
    printf("\n按Ctrl+C可以提前结束程序\n\n");
    
    // 分配内存（使用标准库函数，这是允许的！）
    long size_bytes = memory_mb * 1024 * 1024;
    char *memory_block = (char*)malloc(size_bytes);
    
    if (memory_block == NULL) {
        printf("内存分配失败！\n");
        return 1;
    }
    
    printf("内存分配成功！开始消耗内存...\n");
    
    // 填充内存以确保物理内存被实际使用
    for (long i = 0; i < size_bytes; i++) {
        memory_block[i] = (char)(i % 256);
    }
    
    printf("内存已填充完成。现在可以使用free或vmstat命令观察内存变化。\n");
    
    // 记录开始时间
    time_t start_time = time(NULL);
    
    // 主循环：保持程序运行并定期访问内存
    int keep_running = 1;
    while (keep_running) {
        // 定期访问内存（防止被优化）
        for (int i = 0; i < 100000; i++) {
            memory_block[(i * 997) % size_bytes] += 1; // 随机访问模式
        }
        
        // 显示状态信息
        time_t current_time = time(NULL);
        int elapsed = (int)(current_time - start_time);
        
        printf("已运行: %d 秒", elapsed);
        if (run_time > 0) {
            printf(" (剩余: %d 秒)", run_time - elapsed);
        }
        printf("\n");
        
        // 检查是否超时
        if (run_time > 0 && elapsed >= run_time) {
            keep_running = 0;
            printf("运行时间到达，程序结束。\n");
        }
        
        // 等待一段时间
        sleep(2);
    }
    
    // 释放内存
    free(memory_block);
    printf("内存已释放，程序退出。\n");
    
    return 0;
}