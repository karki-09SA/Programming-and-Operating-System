# Lab 5: Classification of C functions

Name: Sachit Karki
Module: Programming and Operating Systems

C functions can be sorted into four types, depending on two questions: does the function take arguments, and does it return a value. I wrote one small program for each type. All of them were compiled with gcc and run on Ubuntu inside a Docker container.

---

## Type 1: no arguments, no return value

This function does a job but takes no input and gives nothing back. main calls it and the message is printed from inside the function.

```c
#include <stdio.h>

void print_something(void) {
    printf("No arguments and No return!\n");
}

int main(void) {
    print_something();
    return 0;
}
```

```bash
gcc type1_noargs_noreturn.c -o type1
./type1
```

**Output**

![type 1 output](screenshots/type1_output.png)

---

## Type 2: no arguments, with a return value

get_fixed_number() takes nothing but returns the integer 42. main catches it in the variable n and prints it.

```c
#include <stdio.h>

int get_fixed_number(void) {
    return 42;
}

int main(void) {
    int n = get_fixed_number();
    printf("Got: %d\n", n);
    return 0;
}
```

```bash
gcc type2_noargs_return.c -o type2
./type2
```

**Output**

![type 2 output](screenshots/type2_output.png)

---

## Type 3: with arguments, no return value

print_sum() takes two integers and prints their sum, but returns nothing. The result is printed inside the function, so main cannot use it afterwards.

```c
#include <stdio.h>

void print_sum(int a, int b) {
    printf("Sum is: %d\n", a + b);
}

int main(void) {
    print_sum(5, 3);
    return 0;
}
```

```bash
gcc type3_args_noreturn.c -o type3
./type3
```

**Output**

![type 3 output](screenshots/type3_output.png)

---

## Type 4: with arguments, with a return value

add() takes two integers and returns their sum. main stores the value in result and prints it. This is the most common type, because the caller decides what to do with the answer.

```c
#include <stdio.h>

int add(int a, int b) {
    return a + b;
}

int main() {
    int result = add(5, 3);
    printf("Result: %d\n", result);
    return 0;
}
```

```bash
gcc type4_args_return.c -o type4
./type4
```

**Output**

![type 4 output](screenshots/type4_output.png)

---

## Summary of observations

| Type | Arguments | Return value | Example | Output |
|---|---|---|---|---|
| 1 | none | none | print_something() | No arguments and No return! |
| 2 | none | int | get_fixed_number() | Got: 42 |
| 3 | two ints | none | print_sum(5, 3) | Sum is: 8 |
| 4 | two ints | int | add(5, 3) | Result: 8 |

What I noticed, with the technical details:

- A void return type means the function sends nothing back. Storing the result of a void function in a variable is a compile error. In Type 1 and Type 3 the work happens as a side effect, which here is printing to the screen.
- Writing (void) in the parameter list says the function takes no arguments. Empty brackets used to mean "arguments not specified" in older C standards, so the compiler did not check the calls. The gcc in my container is version 15, which uses C23 by default, where empty brackets also mean no parameters. Writing (void) is still the clearer way.
- On x86-64 Linux the first integer arguments are passed in registers and not on the stack. For add(5, 3) the value 5 goes in edi and 3 goes in esi, and the answer comes back in eax. The caller then copies eax into result.
- A call pushes a return address on the stack, and the return instruction pops it, so the CPU knows where in main to carry on. This is the same last in, first out stack from the lecture.
- The return keyword leaves the function immediately and passes the value back. Any line written after it in the same function never runs.
- Type 3 and Type 4 look alike, but Type 4 hands the value back, so main can print it, store it or use it in another calculation. In Type 3 the value is gone once it is printed.

---

## Learning outcomes

In this lab I learned that every C function can be described by what it takes in and what it gives back. A void function sends nothing back, so its work is a side effect like printing. A function that returns a value hands it to the caller, and main can store it in a variable and use it. I also learned that arguments are copied into the function when it is called, and that return ends the function straight away. Writing all four types showed me that none of them is better than the others. I choose the type based on whether the function needs input, output or both.
