#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>         // Standard input/output functions
#include <string.h>        // String manipulation functions
#include <stdlib.h>        // Memory allocation and utility functions
#include <stdio_ext.h>     // Extra stdio utilities
#include <sys/types.h>     // System data types
#include <sys/stat.h>      // File status functions
#include <fcntl.h>         // File control options
#include <unistd.h>        // POSIX system calls
#include <signal.h>        // Signal handling functions
#include <sys/wait.h>      // Process waiting functions

typedef struct             // Structure used for job control
{
    int job_id;            // Stores job number
    int pid;               // Stores process ID
    char cmd[100];         // Stores command string
    int stopped;           // Indicates stopped state
    int running;           // Indicates running state

} JOB;

extern JOB jobs[100];      // Global job array

extern int job_count;      // Stores total number of jobs

extern int pid;            // Stores current process ID

extern int ret;            // Stores return status

extern char prompt[50];    // Stores shell prompt

extern char current_cmd[100]; // Stores current executing command


#define BUILTIN 1          // Internal command type
#define EXTERNAL 2         // External command type
#define NO_COMMAND 3       // Invalid command type


#define ANSI_COLOR_RED     "\x1b[31m" // Red text color
#define ANSI_COLOR_GREEN   "\x1b[32m" // Green text color
#define ANSI_COLOR_YELLOW  "\x1b[33m" // Yellow text color
#define ANSI_COLOR_BLUE    "\x1b[34m" // Blue text color
#define ANSI_COLOR_MAGENTA "\x1b[35m" // Magenta text color
#define ANSI_COLOR_CYAN    "\x1b[36m" // Cyan text color
#define ANSI_COLOR_RESET   "\x1b[0m"  // Reset terminal color


void scan_input(char *prompt, char *input_string); // Reads shell input

char *get_command(char *input_string); // Extracts command name

void copy_change(char *prompt, char *input_string); // Changes shell prompt

int check_command_type(char *command); // Checks command category

void echo(char *input_string, int status); // Handles echo command

void execute_internal_commands(char *input_string); // Executes builtins

void signal_handler(int sig_num); // Handles signals

void extract_external_commands(char **external_commands); // Loads externals

void execute_external_commands(char *input_string); // Executes external commands

#endif