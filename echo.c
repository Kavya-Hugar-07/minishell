/*
 * Author       : Kavya Hugar
 * Project      : MiniShell - Linux Command Line Interpreter
 * File         : echo.c
 * Description  : Handles special echo expressions supported by MiniShell.
 *                Displays the shell process ID or a supplied exit status.
 *                Can also display the SHELL environment variable.
 * Sample Input : echo $$
 * Sample Output: <shell process ID>
 */

#include"minishell.h"
void echo(char *input_string, int status)
{
    // Print the MiniShell process ID.
    if (strcmp(input_string, "echo $$") == 0)
    {
        printf("%d\n", getpid());
    }

    // Print the status value passed to this function.
    else if (strcmp(input_string, "echo $?") == 0)
    {
        printf("%d\n", status);
    }

    // Print the SHELL environment variable.
    else if (strcmp(input_string, "echo $SHELL") == 0)
    {
        printf("%s\n", getenv("SHELL"));
    }
}
