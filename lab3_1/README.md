# Lab 3.1: GDB, BSS, heap and stack

Name: Sachit Karki | Module: Programming and Operating Systems

I used GDB on `demo.c` to find where the BSS, heap and stack sit in memory. Ubuntu (x86-64) in Docker.

```c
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
```

## Steps

Compile with debug symbols, start GDB and stop before the program ends:

```bash
gcc -g demo.c -o demo
gdb ./demo
(gdb) break 23
(gdb) run
```

Line 23 is blank, so GDB moves the breakpoint to line 24, the next line with code.

## Section map and the BSS

```
(gdb) info files
```

**Output**

![info files](screenshots/info_files_bss.png)

```
(gdb) print &bss_global_var
```

**Output**

![bss address](screenshots/print_bss_address.png)

`bss_global_var` is at `0x5f66a147a014`, inside `.bss` (`0x5f66a147a010` to `0x5f66a147a018`).

```
(gdb) shell readelf -l demo
```

**Output**

![readelf](screenshots/readelf_l.png)

The `RW` LOAD segment holds `.data` and `.bss`, and `GNU_STACK` is `RW`, so the stack is not executable.

## Heap and stack

```
(gdb) info proc mappings
```

**Output**

![mappings](screenshots/info_proc_mappings.png)

```
(gdb) print stack_local_var
(gdb) print &stack_local_var
(gdb) x/4wx $sp
(gdb) print heap_ptr
(gdb) x/1wd heap_ptr
```

**Output**

![stack and heap values](screenshots/stack_heap_values.png)

| Segment | Start | End |
|---|---|---|
| .bss | 0x5f66a147a010 | 0x5f66a147a018 |
| [heap] | 0x5f66df0e4000 | 0x5f66df105000 |
| [stack] | 0x7ffd1db4b000 | 0x7ffd1db6c000 |

`stack_local_var` is 42 at `0x7ffd1db6a27c`, inside `[stack]`, and the last word of `x/4wx $sp` is `0x2a`, which is 42. `heap_ptr` is `0x5f66df0e4010`, inside `[heap]`, and `x/1wd heap_ptr` shows 99.

## What x/1wd means

`x` examines memory. `1` is how many units to show, `w` is the unit size (a 4-byte word), and `d` is the format (signed decimal). So it reads one 4-byte word at the address and prints it as a decimal number.

## Post-lab questions

**Do the stack and heap move toward each other?** The gap between the end of the heap and the start of the stack is `0x7ffd1db4b000 - 0x5f66df105000 = 0x20963ea46000`, about 35.8 trillion bytes. The heap grows up and the stack grows down, so after growing by `dh` and `ds` bytes the gap is `gap - (dh + ds)`, which can only get smaller.

**Same program in two terminals?** The addresses will be different, because Linux randomizes them on every run. Even with the same virtual address, each process has its own page table, so it points to different physical memory. That is process isolation.

## Learning outcomes

I learned how to use GDB to stop a program and look at its memory. I found the BSS, heap and stack in real addresses and checked that each variable sits inside its segment. I also learned that `x/1wd` reads one word as a decimal number, and that the heap grows up while the stack grows down.
