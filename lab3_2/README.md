# Lab 3.2: GDB, text and data segments

Name: Sachit Karki | Module: Programming and Operating Systems

I used GDB on `demo2.c` to look at the text, read-only and data segments, and at how an integer is stored in memory. Ubuntu (x86-64) in Docker.

```c
#include <stdio.h>


int data_global_var = 0x12345678;


const char *text_string_literal = " Text_Segment_Verification";


void check_execution() {
    printf("Executing within the text segment instruction block.\n");
}

int main() {
    printf("Addresses:\n");
    printf("Data (Global Initialized): %p\n", (void*)&data_global_var);
    printf("Text String (ROData): %p\n", (void*)text_string_literal);
    printf("Text Code (Function): %p\n", (void*)&check_execution);

    check_execution();


    printf("Ready for Text/Data segment inspection!\n");
    return 0;
}
```

## Compile and breakpoint

```bash
gcc -g demo2.c -o demo2
gdb ./demo2
(gdb) break 22
(gdb) run
```

**Output**

![compile](screenshots/cat_n_gcc.png)

![breakpoint and run](screenshots/gdb_break_run.png)

Line 22 is blank, so GDB put the breakpoint on line 23.

## Section map

```
(gdb) info files
```

**Output**

![sections](screenshots/info_files_data_bss.png)

| Section | Start | End |
|---|---|---|
| .text | 0x57a46515d080 | 0x57a46515d20f |
| .rodata | 0x57a46515e000 | 0x57a46515e0e8 |
| .data | 0x57a465160000 | 0x57a465160020 |
| .bss | 0x57a465160020 | 0x57a465160028 |

The program printed `check_execution` at `0x57a46515d169` (inside `.text`), the string at `0x57a46515e008` (inside `.rodata`) and `data_global_var` at `0x57a465160010` (inside `.data`). The text code is the lowest, then the read-only string, then the data. `.data` is below `.bss`.

## Data and byte order

```
(gdb) print &data_global_var
(gdb) x/wx &data_global_var
(gdb) print text_string_literal
(gdb) x/s text_string_literal
(gdb) print &text_string_literal
(gdb) x/4xb &data_global_var
```

**Output**

![data commands](screenshots/data_commands.png)

`x/wx` shows `0x12345678`, but `x/4xb` shows the four bytes one by one: `0x78 0x56 0x34 0x12`. The lowest address holds the least significant byte, so my system is little-endian.

## Questions

**Which architecture?** The sample trace in the lab sheet is ARM64 (aarch64). Mine is x86-64.

**Why does the OS keep .text and .rodata apart if both are read-only?** Permissions are set per page. Code needs read and execute, constants only need read, and mixing them would make the constants executable. Instructions and data also go through different CPU caches, so keeping each kind together suits the caches better.

## Learning outcomes

I learned how the compiled program is split into text, read-only data, data and BSS, and that each of my variables and functions sits inside its own section. I saw with `x/4xb` that my machine stores the number 0x12345678 with the lowest byte first, which means little-endian. I also learned that GDB moves a breakpoint to the next line with real code.
