#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int global_var = 150;      /* initialized global -> Data segment */
int bss_var;               /* uninitialized global -> BSS segment */

int main() {
    int local_var = 30;                         /* local -> Stack */
    static int local_static = 20;               /* static -> Data */
    int *heap_var = (int *)malloc(sizeof(int)); /* dynamic -> Heap */
    *heap_var = 500;

    printf("======= Variable Addresses =======\n\n");
    printf("global_var      : %p  (Data segment)\n", (void *)&global_var);
    printf("local_static    : %p  (Data segment)\n", (void *)&local_static);
    printf("bss_var         : %p  (BSS segment)\n",  (void *)&bss_var);
    printf("local_var       : %p  (Stack segment)\n", (void *)&local_var);
    printf("&heap_var (ptr) : %p  (Stack - pointer itself)\n", (void *)&heap_var);
    printf("heap_var (data) : %p  (Heap - allocated data)\n", (void *)heap_var);

    uintptr_t stack_addr = (uintptr_t)&local_var;
    uintptr_t heap_addr  = (uintptr_t)heap_var;
    printf("\nStack - Heap difference = %llu bytes\n",
           (unsigned long long)(stack_addr - heap_addr));

    free(heap_var);
    return 0;
}
