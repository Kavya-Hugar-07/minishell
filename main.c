/*
 * Author       : Kavya Hugar
 * Project      : MiniShell - Linux Command Line Interpreter
 * File         : main.c
 * Description  : Initializes the MiniShell prompt, signal handlers, and external command list.
 *                Sets up shared process and job tracking information.
 *                Starts the interactive command-reading loop.
 * Sample Input : pwd
 * Sample Output: minishell$ /path/to/current/directory
 */

#include "minishell.h"
char *external_commands[200];
pid_t pid;
struct node *head = NULL;
int main()
{
    char input_string[100];
    char prompt[30] = "minishell$";

    
    // Clear the terminal before displaying the prompt.
    system("clear");
    // Register the shell signal handlers.
    signal(SIGINT, signal_handler);
    signal(SIGTSTP, signal_handler);
signal(SIGCHLD, signal_handler);
    // Load the external command names from the file.
    extract_external_commands(external_commands);

    // Enter the interactive command loop.
    scan_input(prompt, input_string);

    return 0;
}
