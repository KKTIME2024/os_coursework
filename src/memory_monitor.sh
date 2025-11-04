#!/bin/bash
echo "内存监控脚本 - 每2秒刷新一次"
echo "按Ctrl+C停止监控"
echo "================================"

# 持续监控内存使用情况
while true; do
    echo "当前时间: $(date)"
    free -m
    echo "================================"
    sleep 1
done