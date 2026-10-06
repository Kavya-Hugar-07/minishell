/*
 * Author       : Kavya Hugar
 * Project      : MiniShell - Linux Command Line Interpreter
 * File         : signal_handler.c
 * Description  : Handles interrupt, terminal-stop, and child-exit signals.
 *                Maintains shell prompt behavior for selected signals.
 *                Reaps exited children and updates the job list.
 * Sample Input : Ctrl+C at idle prompt
 * Sample Output: minishell$
 */

#include "minishell.h"

void signal_handler(int sig_num)
{
    // Handle Ctrl+C when the shell receives SIGINT.
    if (sig_num == SIGINT)
    {
        if (pid == 0)
        {
            printf("\nminishell$");
        }
    }

    // Handle Ctrl+Z when the shell receives SIGTSTP.
    if (sig_num == SIGTSTP)
    {
        if (pid == 0)
        {
            printf("\nminishell$");
        }
    }
    // Check whether a child has exited.
    else if (sig_num == SIGCHLD)
{
    int status;
    pid_t child_pid;

    // Reap a child without blocking the shell.
    child_pid = waitpid(-1, &status, WNOHANG);

    if (child_pid > 0)
    {
        if (WIFEXITED(status))
        {
            // Remove the exited process from the job list.
            delete_job(child_pid);
        }
    }
}
}
