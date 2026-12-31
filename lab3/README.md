# Lab 3: Data types and memory segments

Name: Sachit Karki | Module: Programming and Operating Systems

Two small C programs, compiled with gcc and run on Ubuntu (x86-64) inside Docker.

## Part 1: Data type sizes

`datatypes.c` prints the size of the main C types with `sizeof`.

```c
#include <stdio.h>

int main() {
    printf("=== Data Type Sizes on This System ===\n\n");

    printf("char:          %zu bytes\n", sizeof(char));
    printf("int:           %zu bytes\n", sizeof(int));
    printf("float:         %zu bytes\n", sizeof(float));
    printf("double:        %zu bytes\n", sizeof(double));
    printf("long:          %zu bytes\n", sizeof(long));
    printf("unsigned int:  %zu bytes\n", sizeof(unsigned int));
    printf("long long:     %zu bytes\n", sizeof(long long));
    printf("pointer:       %zu bytes\n", sizeof(int*));

    return 0;
}
```

**Output**

![data type sizes](screenshots/datatypes.png)

The sizes match the 64-bit column of Table I in the lab sheet.

Why can `sizeof(long)` differ? On a 32-bit system a long is 4 bytes. On 64-bit Linux it is 8 bytes, the same as a pointer. 64-bit Windows keeps long at 4 bytes, so it depends on the operating system too.

## Part 2: Variable addresses

`lab3.c` prints the address of a variable from each memory segment.

```c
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
```

**Compile (no warnings)**

![compile](screenshots/memory_compile.png)

**Output, run 1**

![run 1](screenshots/memory_run1.png)

**Output, run 2**

![run 2](screenshots/memory_run2.png)

- Lowest addresses are the data and BSS variables, then the heap, and the stack is highest.
- Stack minus heap was 32308606883372 bytes in run 1 and 39018641060988 bytes in run 2.
- The addresses are different in each run because Linux randomizes them (ASLR), but the order stays the same.

## Learning outcomes

I learned how big each C type is on my machine and that `long` depends on the system. I also saw that global, heap and stack variables sit in separate parts of memory, with the stack at the highest addresses. Running the program twice showed me that the addresses change every time, but the layout does not.
