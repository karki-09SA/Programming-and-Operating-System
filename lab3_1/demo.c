#include <stdio.h>
#include <stdlib.h>


int bss_global_var;

int main() {

    int stack_local_var = 42;


    int *heap_ptr = (int *)malloc(sizeof(int));
    if (heap_ptr == NULL) {
        return 1;
    }
    *heap_ptr = 99;

    printf("Addresses:\n");
    printf("BSS (Global): %p\n", (void*)&bss_global_var);
    printf("Stack (Local): %p\n", (void*)&stack_local_var);
    printf("Heap (Dynamic): %p\n", (void*)heap_ptr);


    printf("Ready for GDB inspection!\n");

    free(heap_ptr);
    return 0;
}
