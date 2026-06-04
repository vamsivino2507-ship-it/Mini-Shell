🐚 Mini Shell — Command Line Interpreter
A Unix-like shell built from scratch in C, supporting built-in and external command execution, multi-command piping, background/foreground job control, and custom signal handling.

Features

Built-in command execution — handles 30+ shell built-ins internally
External command execution — runs any command listed in external.txt
Multi-command piping — chains commands with | (e.g., ls | grep .c | wc -l)
Job control — background/foreground process management with jobs, fg, bg
Signal handling — custom SIGINT (Ctrl+C) and SIGTSTP (Ctrl+Z) handlers that propagate signals to child processes without killing the shell
Custom prompt — change the shell prompt at runtime using PS1=yourprompt
Special variables — echo $$ (PID), echo $? (last exit status), echo $SHELL


File Structure
minishell/
├── main.c          # Entry point, shell loop, input scanning, command dispatch
├── signal.c        # SIGINT and SIGTSTP signal handlers, job tracking
├── main.h          # Header — structs, macros, extern declarations, prototypes
└── external.txt    # List of supported external commands (one per line)

Build & Run
bash# Compile
gcc main.c signal.c -o minishell

# Run
./minishell

Requires GCC and a Linux environment.


Usage
Basic commands
bashminishell$ ls
minishell$ pwd
minishell$ echo Hello World
minishell$ cd /home/user
Piping
bashminishell$ ls | grep .c
minishell$ cat file.txt | sort | uniq
minishell$ ps aux | grep bash | wc -l
Job Control
bashminishell$ sleep 100          # run a process
# Press Ctrl+Z to stop it
minishell$ jobs               # list stopped/running jobs
minishell$ bg                 # resume last stopped job in background
minishell$ fg                 # bring last job to foreground
Signal Handling
Key ComboBehaviourCtrl+CSends SIGINT to the foreground child; shell continues runningCtrl+ZSends SIGTSTP to the foreground child; job is added to job list as Stopped
Custom Prompt
bashminishell$ PS1=myshell>
myshell> ls
Special Variables
bashminishell$ echo $$       # prints shell PID
minishell$ echo $?       # prints exit status of last command
minishell$ echo $SHELL   # prints shell path

Supported Built-in Commands
echo printf read cd pwd pushd popd dirs let eval set unset export declare typeset readonly getopts source exit exec shopt caller true type hash jobs fg bg bind help

Key Implementation Details

Command classification — each input is checked against the built-ins array first, then against external.txt; unrecognised input reports NO_command
Piping — dynamically creates pipe_count pipes, forks a child per stage, wires dup2 for stdin/stdout redirection, and waits for all children
Job tracking — stopped jobs are stored in a JOB struct array with PID, command string, and state flags (stopped/running)
Signal safety — parent shell ignores SIGINT/SIGTSTP by default; handlers only act when a child PID is active (pid > 0)


Author
Vamsi D
