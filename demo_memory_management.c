#include <stdio.h>
#include "include/memory_management.h"

int main() {
    // Initialize memory pool
    initialize_memory_pool();
    
    // Print initial heap status
    printf("Initial heap status:\n");
    print_heap();
    
    // Allocate first block of memory
    printf("\nCalling _malloc(100)\n");
    void* ptr1 = _malloc(100);
    if (ptr1 != NULL) {
        printf("Allocated: %p\n", ptr1);
        print_heap();
    } else {
        printf("Allocation failed\n");
    }
    
    // Allocate second block of memory
    printf("\nCalling _malloc(200)\n");
    void* ptr2 = _malloc(200);
    if (ptr2 != NULL) {
        printf("Allocated: %p\n", ptr2);
        print_heap();
    } else {
        printf("Allocation failed\n");
    }
    
    // Allocate third block of memory
    printf("\nCalling _malloc(150)\n");
    void* ptr3 = _malloc(150);
    if (ptr3 != NULL) {
        printf("Allocated: %p\n", ptr3);
        print_heap();
    } else {
        printf("Allocation failed\n");
    }
    
    // Free first block
    printf("\nCalling _free(%p)\n", ptr1);
    _free(ptr1);
    print_heap();
    
    // Free second block
    printf("\nCalling _free(%p)\n", ptr2);
    _free(ptr2);
    print_heap();
    
    // Free third block
    printf("\nCalling _free(%p)\n", ptr3);
    _free(ptr3);
    print_heap();
    
    return 0;
}