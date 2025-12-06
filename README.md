# XJCO2211 内存管理项目

## 项目概述

本项目是XJCO2211操作系统课程的内存管理作业，实现了自定义的内存分配器和内存监控工具。

## 功能特性

### 1. 自定义内存分配器
- 实现了 `_malloc()` 和 `_free()` 函数
- 使用分离空闲链表（快速适应算法）管理内存块
- 支持8字节内存对齐
- 内存块分裂功能
- 动态内存池扩展（使用mmap系统调用）
- 边界标签技术用于块管理
- 完善的错误处理和指针验证机制

### 2. 内存使用监控
- `memory_consumption` 程序用于测试内存分配和监控
- 支持指定内存大小和运行时间参数

### 3. 测试套件
- 基本内存管理测试
- 综合功能测试
- 边界条件测试
- 动态扩展测试

## 项目结构

```
os_coursework/
├── .gitignore                        # Git忽略文件配置
├── ISSUES.md                         # 问题跟踪文档
├── Makefile                          # 构建系统
├── README.md                         # 项目说明文档
├── XJCO2211_compliance_report.txt    # 合规性报告
├── demo_memory_management.c          # 演示程序
├── docs/                             # 文档目录
├── include/
│   └── memory_management.h           # 内存管理头文件
├── src/
│   ├── memory_management.c           # 内存管理实现
│   └── memory_consumption.c          # 内存消耗监控
├── submission_excluded/              # 不需要提交的文件
├── tests/
│   ├── boundary_test.c               # 边界测试
│   ├── comprehensive_test.c          # 综合测试
│   ├── dynamic_expansion_test.c      # 动态扩展测试
│   ├── memory_management_test.c      # 基本测试
│   ├── mmap_test.c                   # mmap功能测试
│   ├── return_to_os_test.c           # 内存返回OS测试
│   └── simple_expansion_test.c       # 简单扩展测试
└── 完成情况报告.md                     # 项目完成报告
```

## 构建和运行

### 构建所有目标
```bash
make all
```

### 运行内存消耗监控
```bash
# 分配10MB内存，运行30秒
./memory_consumption 10 30

# 分配100MB内存，直到手动终止
./memory_consumption 100
```

### 运行测试
```bash
# 基本内存管理测试
make run_mm_test

# 综合测试
make run_comprehensive_test

# 边界条件测试
make run_boundary_test

# 动态扩展测试
make run_dynamic_expansion_test

# 简单扩展测试
make run_simple_expansion_test

# 内存返回OS测试
make run_return_to_os_test

# mmap功能测试
make run_mmap_test
```

### 清理构建文件
```bash
make clean
```

## 核心实现细节

### 内存块结构
- 使用 `block_t` 结构体表示内存块头部
- 使用边界标签 `boundary_tag` 记录块信息
- 分离空闲链表按块大小分类管理空闲块

### 内存分配策略
- 快速适应算法：根据请求大小查找最合适的空闲链表
- 块分裂：当找到的块过大时，分裂为两个块
- 内存扩展：当没有足够大的空闲块时，使用mmap扩展内存池

### 内存释放策略
- 检查块的有效性和完整性
- 将块加入对应大小类的空闲链表
- 尝试合并相邻空闲块（当前在mmap实现中禁用）
- 尝试将大内存块返回给操作系统

## 测试覆盖

- ✅ 基本内存分配和释放
- ✅ 零大小分配处理
- ✅ 内存对齐验证
- ✅ 块分裂功能
- ✅ 重复释放检测
- ✅ 释放非分配内存的安全处理
- ✅ 动态内存池扩展
- ✅ 内存返回操作系统
- ✅ mmap系统调用功能
- ✅ 边界标签技术实现
- ✅ 分离空闲链表管理

## 注意事项

1. 本项目使用mmap系统调用管理内存，而不是传统的sbrk
2. 内存合并功能在当前实现中被禁用
3. 所有分配的内存块都保证8字节对齐
4. 支持多种边界条件测试，确保系统稳定性
