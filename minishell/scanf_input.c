//Name:VAMSI D
//Roll no:25039_005
//date:28-05_2026



#include<stdio.h>          // Standard input/output functions
#include<string.h>         // String handling functions
#include"main.h"           // User-defined header file


char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
                    "set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
                    "exit", "exec", "shopt", "caller", "true", "type", "hash", "jobs","fg","bg","bind", "help", NULL};

char *external_commands[200];   // Stores external commands

char command[100];              // Stores extracted command
int status;                     // Stores child exit status
int pid = 0;                    // Stores process id

JOB jobs[100];                  // Job array for background processes

int job_count = 0;              // Total jobs count

int ret = 0;                    // Return status

char current_cmd[100];          // Stores current command



void scan_input(char *prompt, char *input_string)
{
    signal(SIGINT, signal_handler);     // Register SIGINT handler
    signal(SIGTSTP, signal_handler);    // Register SIGTSTP handler

    while (1)                           // Infinite shell loop
    {
        printf("%s", prompt);           // Print shell prompt
        fflush(stdout);                 // Flush output buffer

        int ret = scanf("%[^\n]", input_string); // Read input until newline

        getchar();                      // Remove '\n' from input buffer

        if (ret <= 0)                   // Ignore empty input
        {
            continue;
        }

        if (strncmp(input_string, "PS1=", 4) == 0) // Check prompt change
        {
            if (input_string[4] == ' ' || input_string[4] == 0)
            {
                printf("PS1:command not found");
            }
            else
            {
                strcpy(prompt, input_string + 4); // Update prompt
            }
        }
        else
        {
            strcpy(current_cmd, input_string); // Save current command

            extract_external_commands(external_commands); // Load external commands

            char *command = get_command(input_string); // Extract command name

            int UV = check_command_type(command); // Check command type

            if (UV == BUILTIN)
            {
                printf("Internal command\n");

                execute_internal_commands(input_string); // Execute builtin
            }
            else if (UV == EXTERNAL)
            {
                printf("External command\n");

                execute_external_commands(input_string); // Execute external
            }
            else
            {
                printf("NO_command\n"); // Invalid command
            }
        }
    }
}



char *get_command(char *input_string)
{
    int i;

    for (i = 0; input_string[i] != ' ' && input_string[i] != 0; i++)
    {
        command[i] = input_string[i]; // Copy command word
    }

    command[i] = 0; // Null terminate

    return command; // Return command
}



int check_command_type(char *command)
{
    for (int i = 0; builtins[i] != 0; i++)
    {
        if (strcmp(builtins[i], command) == 0)
        {
            return BUILTIN; // Found internal command
        }
    }

    for (int i = 0; external_commands[i] != 0; i++)
    {
        if (strcmp(external_commands[i], command) == 0)
        {
            return EXTERNAL; // Found external command
        }
    }

    return NO_COMMAND; // Command not found
}



void extract_external_commands(char **external_commands)
{
    int file = open("external.txt", O_RDONLY); // Open file

    if (file == -1)
    {
        perror("ERROR:\n");
        return;
    }

    char buffer[50]; // Temporary read buffer
    int size;

    char str[1000]; // Temporary command string

    int p = 0, m = 0;

    while ((size = read(file, buffer, sizeof(buffer))) > 0)
    {
        for (int i = 0; i < size; i++)
        {
            if (buffer[i] != '\n')
            {
                str[p++] = buffer[i]; // Build command string
            }
            else
            {
                str[p] = 0;

                external_commands[m] = malloc(strlen(str) + 1);

                strcpy(external_commands[m], str);

                m++;

                p = 0;
            }
        }
    }

    if (p > 0)
    {
        str[p] = '\0';

        external_commands[m] = malloc(strlen(str) + 1);

        strcpy(external_commands[m], str);

        m++;
    }

    external_commands[m] = NULL; // End of array

    close(file); // Close file
}



void execute_internal_commands(char *input_string)
{
    if (strcmp(command, "cd") == 0)
    {
        chdir(&input_string[3]); // Change directory
    }

    else if (strcmp(input_string, "pwd") == 0)
    {
        char buffer[100];

        getcwd(buffer, sizeof(buffer)); // Get current directory

        printf("%s\n", buffer);
    }

    else if (strcmp(command, "echo") == 0)
    {
        if (strcmp(input_string, "echo $$") == 0)
        {
            printf("%d\n", getpid()); // Print shell PID
        }

        else if (strcmp(input_string, "echo $?") == 0)
        {
            printf("%d\n", WEXITSTATUS(status)); // Print exit status
        }

        else if (strcmp(input_string, "echo $SHELL") == 0)
        {
            printf("Shell directory:%s\n", getenv("SHELL"));
        }
    }

    else if (strcmp(input_string, "jobs") == 0)
    {
        for (int i = 0; i < job_count; i++)
        {
            if (waitpid(jobs[i].pid, NULL, WNOHANG) > 0)
            {
                jobs[i].running = 0;
                jobs[i].stopped = 0;
            }
        }

        int active = 0;

        for (int i = 0; i < job_count; i++)
        {
            if (jobs[i].stopped || jobs[i].running)
            {
                active++;
            }
        }

        int count = 0;

        for (int i = 0; i < job_count; i++)
        {
            if (jobs[i].stopped || jobs[i].running)
            {
                count++;

                if (count == active)
                {
                    printf("[%d]+ ", jobs[i].job_id);
                }

                else if (count == active - 1)
                {
                    printf("[%d]- ", jobs[i].job_id);
                }

                else
                {
                    printf("[%d]  ", jobs[i].job_id);
                }

                if (jobs[i].stopped)
                {
                    printf("Stopped ");
                }

                else if (jobs[i].running)
                {
                    printf("Running ");
                }

                printf("%s\n", jobs[i].cmd);
            }
        }
    }

    else if (strcmp(input_string, "bg") == 0)
    {
        int index = -1;

        for (int i = job_count - 1; i >= 0; i--)
        {
            if (jobs[i].stopped)
            {
                index = i;
                break;
            }
        }

        if (index != -1)
        {
            kill(jobs[index].pid, SIGCONT); // Continue stopped job

            jobs[index].running = 1;
            jobs[index].stopped = 0;

            printf("[%d]+ %s &\n", jobs[index].job_id, jobs[index].cmd);
        }
    }

    else if (strcmp(input_string, "fg") == 0)
    {
        int index = -1;

        for (int i = job_count - 1; i >= 0; i--)
        {
            if (jobs[i].stopped || jobs[i].running)
            {
                index = i;
                break;
            }
        }

        if (index != -1)
        {
            pid = jobs[index].pid;

            printf("%s\n", jobs[index].cmd);

            kill(pid, SIGCONT); // Continue process

            jobs[index].running = 1;
            jobs[index].stopped = 0;

            waitpid(pid, &ret, WUNTRACED); // Wait for process

            if (WIFEXITED(ret))
            {
                jobs[index].running = 0;
            }

            else if (WIFSTOPPED(ret))
            {
                jobs[index].stopped = 1;
            }

            pid = 0;
        }
    }

    else if (strcmp(input_string, "exit") == 0)
    {
        exit(0); // Exit shell
    }
}



void execute_external_commands(char *input_string)
{
    int flag = 0;

    for (int i = 0; input_string[i] != 0; i++)
    {
        if (input_string[i] == '|')
        {
            flag = 1; // Pipe detected
            break;
        }
        else
        {
            flag = 0;
        }
    }

    if (flag == 1)
    {
        char *argv[100];

        int k = 0;

        argv[k] = strtok(input_string, " ");

        while (argv[k] != 0)
        {
            k++;

            argv[k] = strtok(NULL, " ");
        }

        int pipe_count = 0;

        int pipe_array[100], p = 0;

        pipe_array[p++] = 0;

        for (int j = 0; argv[j] != 0; j++)
        {
            if (strcmp(argv[j], "|") == 0)
            {
                pipe_count++;

                argv[j] = NULL;

                pipe_array[p++] = j + 1;
            }
        }

        int pipes[pipe_count][2];

        for (int i = 0; i < pipe_count; i++)
        {
            pipe(pipes[i]); // Create pipes
        }

        for (int i = 0; i < p; i++)
        {
            pid = fork();

            if (pid == 0)
            {
                if (i != 0)
                {
                    dup2(pipes[i - 1][0], STDIN_FILENO); // Read from previous pipe
                }

                if (i != p - 1)
                {
                    dup2(pipes[i][1], STDOUT_FILENO); // Write to next pipe
                }

                for (int j = 0; j < pipe_count; j++)
                {
                    close(pipes[j][0]);
                    close(pipes[j][1]);
                }

                execvp(argv[pipe_array[i]], &argv[pipe_array[i]]);
            }
        }

        for (int j = 0; j < pipe_count; j++)
        {
            close(pipes[j][0]);
            close(pipes[j][1]);
        }

        for (int i = 0; i < p; i++)
        {
            wait(NULL); // Wait for all child processes
        }
    }

    else
    {
        pid = fork();

        if (pid == -1)
        {
            perror("ERROR:\n");
            return;
        }

        else if (pid == 0)
        {
            signal(SIGINT, SIG_DFL); // Default SIGINT handling

            signal(SIGTSTP, SIG_DFL); // Default SIGTSTP handling

            int i = 0;

            char *argv[100];

            argv[i] = strtok(input_string, " ");

            while (argv[i] != NULL)
            {
                i++;

                argv[i] = strtok(NULL, " ");
            }

            execvp(argv[0], argv); // Execute command
        }

        else
        {
            waitpid(pid, &status, WUNTRACED); // Parent waits
        }
    }
}