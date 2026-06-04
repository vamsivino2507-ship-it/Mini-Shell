#include "main.h"          // User-defined header file
#include <stdio.h>         // Standard input/output functions
#include <signal.h>        // Signal handling functions

char prompt[50] = "minishell$"; // Default shell prompt

int main()
{
    system("clear");       // Clear terminal screen

    char input_string[50]; // Buffer to store user input

    scan_input(prompt, input_string); // Start shell input handling
}