# Lab 2: Investigating Process Lifecycles and OS Interaction

Module: Programming and Operating System
Name: Sachit Karki

In this lab I wrote five small C programs that talk to the Linux kernel. They ask for their own process ID, wait for some time, and send an exit code back to the shell. Everything was compiled with gcc and run on Ubuntu inside a Docker container.

Note: the lab sheet says "Lab 3" inside the PDF, but the file is Lab 2, so I named everything lab2.

---

## Task 1: The long-running process

### Theory

A process is a program that is currently running. The OS gives it a PID and keeps track of it in its process table. Servers can run for days or months, so an admin needs a way to look at a process while it is still alive. `ps` does that.

My program prints a message, loops 30 times and calls `sleep(1)` in each round, then prints another message. While it sleeps the kernel does not give it CPU time, which is why `ps` shows its state as `S` (sleeping).

I ran it with `&` so it goes to the background. That keeps the shell free, so I could use a second terminal to inspect it.

### Code (task1_alive.c)

```c
#include <stdio.h>
#include <unistd.h>

int main() {
    printf("I am starting...\n");

    // Loop for 30 seconds
    for(int i = 1; i <= 30; i++) {
        sleep(1); // Pauses execution for 1 second
    }

    printf("I am finished.\n");
    return 0;
}
```

### Flow diagram

```mermaid
flowchart TD
    A([Start]) --> B[Print I am starting]
    B --> C[i = 1]
    C --> D{"i <= 30 ?"}
    D -- yes --> E[sleep 1 second]
    E --> F[i = i + 1]
    F --> D
    D -- no --> G[Print I am finished]
    G --> H([return 0 and exit])
```

### Commands

Terminal 1:

```bash
gcc task1_alive.c -o task1
./task1 &
```

Terminal 2 (same container, opened with `docker exec`):

```bash
ps aux | grep task1
```

### Screenshots

Terminal 2 while the program was running. The line ending in `./task1` is my process (PID 26 in this run), with state `S`. The other line is only `grep` finding itself.

![task1 alive](screenshots/task1_1.png)

Terminal 1 after 30 seconds, showing "I am finished."

![task1 finished](screenshots/task1_2.png)

Terminal 2 after it finished. Only the `grep` line is left, so the process is gone.

![task1 ps after](screenshots/task1_3.png)

### What I learned

The process only shows up in `ps` while it is alive. Once the loop ends and `main` returns, the OS removes it, and `ps` finds nothing.

---

## Task 2: Process identity (PID and PPID)

### Theory

Every process in Linux gets a unique number called the PID. The process that started it is its parent, and that number is the PPID. When I run a program from the terminal, the parent is the shell I typed the command in. Every process has a parent except the very first one the kernel starts.

`getpid()` gives the PID of the running process and `getppid()` gives the PID of its parent. Both come from `unistd.h` and return a `pid_t`.

### Code (task2_identity.c)

```c
#include <stdio.h>
#include <unistd.h>

int main() {
    // Get current Process ID
    pid_t my_pid = getpid();

    // Get Parent Process ID
    pid_t my_ppid = getppid();

    printf("My PID is: %d\n", my_pid);
    printf("My Parent PID is: %d\n", my_ppid);

    printf("Sleeping for 20 seconds...\n");
    sleep(20);

    return 0;
}
```

### Flow diagram

```mermaid
flowchart TD
    A([Start]) --> B["my_pid = getpid()"]
    B --> C["my_ppid = getppid()"]
    C --> D[Print PID]
    D --> E[Print parent PID]
    E --> F[Print sleeping message]
    F --> G[sleep 20 seconds]
    G --> H([return 0 and exit])
```

### Commands

```bash
gcc task2_identity.c -o task2
./task2 & sleep 1; ps -p $! -o pid,ppid,cmd; echo "my shell PID is: $$"
```

I put everything in one line so I did not have to copy the PID by hand before the 20 seconds ran out. `$!` is the PID of the last background process, so `ps -p $!` checks the right one. `$$` is the PID of my shell.

### Screenshot

![task2 pid and ppid](screenshots/task2_1.png)

The program printed PID 40 and parent PID 1. `ps` shows the same PID 40 and PPID 1, so the program and the OS agree. My shell PID is also 1, which confirms the parent of `./task2` is my shell.

### What I learned

The lab sheet shows a PPID like 8901, but I got 1. This is because I ran it in a Docker container, where the bash I started is the first process, so it gets PID 1. On a normal Linux terminal the shell would have a larger number. The PID changes every time I run the program, but the PPID stays the same as long as I use the same shell.

---

## Task 3: Exit codes and OS feedback

### Theory

When a program ends, it hands an integer back to the OS. By convention 0 means success and any other number means something went wrong. The shell keeps the exit code of the last command in the variable `$?`, so I can read it with `echo $?`.

This matters because scripts and automation pipelines use the exit code to decide what to do next. If a step returns non-zero, the pipeline can stop instead of carrying on with a broken result.

In C the exit code is whatever `main` returns. `return 0;` tells the OS it worked and `return 1;` tells it there was an error.

### Code (task3_exit.c)

```c
#include <stdio.h>

int main() {
    int num;
    printf("Enter a number (positive for success, negative for fail): ");
    scanf("%d", &num);

    if (num > 0) {
        printf("Success\n");
        return 0; // Tell OS: Success
    } else {
        printf("Failure\n");
        return 1; // Tell OS: Error
    }
}
```

### Flow diagram

```mermaid
flowchart TD
    A([Start]) --> B[Ask for a number]
    B --> C[Read num with scanf]
    C --> D{"num > 0 ?"}
    D -- yes --> E[Print Success]
    E --> F([return 0])
    D -- no --> G[Print Failure]
    G --> H([return 1])
```

### Commands

```bash
gcc task3_exit.c -o task3

# Scenario A: positive input
./task3
# Enter: 5
echo $?

# Scenario B: negative input
./task3
# Enter: -1
echo $?
```

I ran `echo $?` straight after each run. If I run any other command in between, `$?` gets overwritten and shows the wrong number.

### Screenshot

![task3 exit codes](screenshots/task3_1.png)

Scenario A: I entered 5, the program printed `Success` and `echo $?` showed `0`.

Scenario B: I entered -1, the program printed `Failure` and `echo $?` showed `1`.

### What I learned

The exit code is not something the program prints on the screen. It is a separate value that goes back to the shell. The text on screen and the exit code usually agree here, but they are two different things.

I also noticed that 0 counts as a failure in this program, because the condition is `num > 0` and 0 is not greater than 0. So only positive numbers give exit code 0.

---

## Task 4: Standard I/O streams

### Theory

The OS gives every process three standard streams when it starts: standard input (stdin), standard output (stdout) and standard error (stderr). By default stdin is the keyboard and stdout is the terminal screen.

`scanf` reads from stdin and `printf` writes to stdout. So when my program asks for a name, the OS is passing the keys I type into the program through stdin, and the greeting goes back to the screen through stdout.

One thing about `scanf("%s", name)`: it stops reading at the first space, so a name like "Sachit Karki" would only store "Sachit". It also has no length limit, and `name` only holds 50 characters, so a very long input could write past the end of the array (a buffer overflow). Writing `%49s` instead would limit it. I did not test these two cases, I only know them from the theory.

### Code (task4_input.c)

```c
#include <stdio.h>

int main() {
    char name[50];

    printf("Enter your name: ");
    // Read string from standard input
    scanf("%s", name);

    printf("Hello, %s! Welcome to OS Class.\n", name);
    return 0;
}
```

### Flow diagram

```mermaid
flowchart TD
    A([Start]) --> B[Print Enter your name]
    B --> C["Read name from stdin with scanf"]
    C --> D["Print Hello name, Welcome to OS Class"]
    D --> E([return 0 and exit])
```

### Commands

```bash
gcc task4_input.c -o task4
./task4
```

### Screenshot

![task4 input and output](screenshots/task4_1.png)

I typed `Sachit` and the program printed `Hello, Sachit! Welcome to OS Class.`

### What I learned

The program does not read the keyboard directly. It asks the OS for input through stdin and sends its output through stdout, and the OS handles the actual keyboard and screen. This is also why input and output can be redirected to files later without changing the C code.

---

## Task 5: Conditional execution and termination

### Theory

Programs often take different paths depending on what the user types. Here the program asks if I want to continue and does something different for each answer. The exit code tells the OS which path was taken, and a script or pipeline running this program can use that code to decide whether to carry on or stop.

The program prints its own PID at the start with `getpid()`. Each run is a new process, so each run gets a new PID.

In the code, the check is `choice == 1`. Any other number (not only 0) goes into the else branch, prints `Exiting...` and returns 1.

### Code (task5_control.c)

```c
#include <stdio.h>
#include <unistd.h>

int main() {
    int choice;

    // Print PID at start
    printf("Current PID: %d\n", getpid());

    printf("Do you want to continue? (1 for Yes, 0 for No): ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("Continuing...\n");
        sleep(5);
        return 0; // Success
    } else {
        printf("Exiting...\n");
        return 1; // Failure/Abort
    }
}
```

### Flow diagram

```mermaid
flowchart TD
    A([Start]) --> B["Print PID with getpid()"]
    B --> C[Ask Do you want to continue]
    C --> D[Read choice with scanf]
    D --> E{"choice == 1 ?"}
    E -- yes --> F[Print Continuing]
    F --> G[sleep 5 seconds]
    G --> H([return 0])
    E -- no --> I[Print Exiting]
    I --> J([return 1])
```

### Commands

```bash
gcc task5_control.c -o task5

# Run 1: choose Yes
./task5
# Enter: 1
echo $?

# Run 2: choose No
./task5
# Enter: 0
echo $?
```

### Screenshot

![task5 control flow](screenshots/task5_1.png)

Run 1: the PID was 37, I entered 1, the program printed `Continuing...`, waited 5 seconds, and `echo $?` showed `0`.

Run 2: the PID was 38, I entered 0, the program printed `Exiting...` straight away, and `echo $?` showed `1`.

### What I learned

The two runs got different PIDs (37 and 38), so every time I start the program the OS makes a new process. The PIDs are small because this is a fresh Docker container with few processes.

Run 1 waited 5 seconds and run 2 did not, so the choice changes how long the process lives as well as the exit code.

---
