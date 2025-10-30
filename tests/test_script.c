// 在VSCode中创建 test.c
#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Hello from WSL!\n");
    printf("PID: %d\n", getpid());
    return 0;
}