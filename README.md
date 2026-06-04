# Mini Shell

## Description

Mini Shell is a simple Linux command interpreter developed in C. It mimics the basic functionality of the Linux terminal by executing both internal (built-in) and external commands. The project also supports signal handling, job control, foreground/background execution, and command pipelines.

This project was developed as part of Linux Systems Programming practice to understand process management, signals, and inter-process communication.

---

## Features

### Internal Commands
- cd
- pwd
- echo $$
- echo $?
- echo $SHELL
- jobs
- fg
- bg
- exit

### External Commands
- Executes Linux commands using `fork()` and `execvp()`.
- External commands are loaded from `external.txt`.

Example:

```bash
ls
date
cat file.txt
mkdir test
```

---

## Pipeline Support

Supports execution of multiple commands connected using the pipe (`|`) operator.

Example:

```bash
ls -l | grep .c | wc -l
```

Implemented using:
- pipe()
- dup2()
- fork()
- execvp()

---

## Signal Handling

### Ctrl + C (SIGINT)

- Interrupts the currently running child process.
- Shell itself remains active.

### Ctrl + Z (SIGTSTP)

- Stops the running process.
- Stores the stopped process in the jobs list.
- Can later be resumed using `bg` or `fg`.

---

## Job Control

The shell maintains a job table using the following structure:

```c
typedef struct
{
    int job_id;
    int pid;
    char cmd[100];
    int stopped;
    int running;
} JOB;
```

Supported commands:

### jobs
Displays all active jobs.

Example:

```bash
minishell$ jobs

[1]+ Stopped sleep 100
[2]- Running  vim
```

### bg

Continues the most recently stopped process in the background.

Example:

```bash
minishell$ bg

[1]+ sleep 100 &
```

### fg

Brings the latest stopped/background process to the foreground.

Example:

```bash
minishell$ fg

sleep 100
```

---

## Custom Prompt

The shell prompt can be changed dynamically.

Example:

```bash
PS1=myShell$
```

Output:

```text
myShell$
```

---

## Project Structure

```
MiniShell/
│
├── main.c
├── scan_input.c
├── signal_handler.c
├── main.h
├── external.txt
└── README.md
```

---

## Working Flow

```
                Start
                  |
                  V
          Display Prompt
                  |
                  V
           Read User Input
                  |
                  V
        Extract Command
                  |
        ------------------
        |                |
        V                V
   Built-in?        External?
        |                |
        V                V
 Execute Internal     fork()
                        |
                     execvp()
                        |
                    waitpid()
                        |
                        V
                 Display Prompt
```

---

## System Calls Used

| System Call | Purpose |
|------------|----------|
| fork() | Creates child process |
| execvp() | Executes external command |
| waitpid() | Waits for child process |
| signal() | Registers signal handler |
| kill() | Sends signal to process |
| pipe() | Creates pipe |
| dup2() | Redirects input/output |
| open() | Opens external.txt |
| read() | Reads file contents |
| close() | Closes file |
| chdir() | Changes directory |
| getcwd() | Gets current working directory |

---

## Compilation

Compile all source files:

```bash
gcc *.c -o minishell
```

Run the program:

```bash
./minishell
```

---

## Sample Output

```text
minishell$ pwd
/home/vamsi

minishell$ ls
main.c
main.h
external.txt

minishell$ echo $$
5231

minishell$ sleep 100

^Z
[1]+ Stopped sleep 100

minishell$ jobs
[1]+ Stopped sleep 100

minishell$ bg
[1]+ sleep 100 &

minishell$ fg
sleep 100

minishell$ exit
```

---

## Concepts Used

- Linux Process Management
- Fork and Exec Family
- Signal Handling
- Job Control
- Pipes
- Inter Process Communication (IPC)
- File Handling
- Dynamic Memory Allocation
- Shell Programming

---

## Future Enhancements

- Input Redirection (`<`)
- Output Redirection (`>`, `>>`)
- Background execution using `&`
- Multiple pipe support enhancement
- Command history
- Auto-completion
- Environment variable expansion
- Alias support

---

## Author

**Name :** Vamsi D

**Domain :** Linux Systems Programming

---
