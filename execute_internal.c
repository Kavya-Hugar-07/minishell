/*
 * Author       : Kavya Hugar
 * Project      : MiniShell - Linux Command Line Interpreter
 * File         : execute_internal.c
 * Description  : Implements selected built-in commands such as cd, pwd, and exit.
 *                Provides basic echo functionality and job listing.
 *                Supports resuming a tracked job using fg or bg.
 * Sample Input : pwd
 * Sample Output: <current working directory>
 */

#include "minishell.h"

void execute_internal_commands(char *input_string)
{
    // Exit the MiniShell process.
    if (strcmp(input_string, "exit") == 0)
    {
        exit(0);
    }

    else if (strcmp(input_string, "pwd") == 0)
    {
        char path[100];

        // Read the current working directory.
        getcwd(path, 100);

        printf("%s\n", path);
    }

    else if (strncmp(input_string, "cd ", 3) == 0)
    {
        // Change the shell working directory.
        chdir(input_string + 3);
    }

    else if (strncmp(input_string, "echo", 4) == 0)
    {
        echo(input_string, 0);
    }
    else if (strcmp(input_string, "jobs") == 0)
{
    // Show the tracked jobs.
    print_jobs();
}
else if(strcmp(input_string, "fg") == 0)
{
    if (head != NULL)
    {
        int status;
        int child_pid = head->child_pid;

        printf("%s\n", head->process_name);

        // Resume the stopped foreground job.
        kill(child_pid, SIGCONT);

        // Wait for the resumed foreground job.
        waitpid(child_pid, &status, WUNTRACED);

        if (WIFEXITED(status))
        {
            delete_job(child_pid);
        }
    }
}
else if(strcmp(input_string, "bg") == 0)
{
    if(head != NULL)
    {
        // Resume the tracked job in the background.
        kill(head->child_pid, SIGCONT);
    }
}
}
