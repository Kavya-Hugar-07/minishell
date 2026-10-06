/*
 * Author       : Kavya Hugar
 * Project      : MiniShell - Linux Command Line Interpreter
 * File         : print.c
 * Description  : Traverses the linked list of tracked jobs.
 *                Checks for completed child processes without blocking.
 *                Prints active entries and removes completed ones.
 * Sample Input : jobs
 * Sample Output: [PID] sleep 30 (when tracked)
 */

#include "minishell.h"

void print_jobs(void)
{
    struct node *temp = head;
    struct node *prev = NULL;
    int status;
    pid_t result;

    while (temp != NULL)
    {
        // Poll this job without blocking.
        result = waitpid(temp->child_pid, &status, WNOHANG);

        if (result == temp->child_pid)
        {
            if (prev == NULL)
                head = temp->link;
            else
                prev->link = temp->link;

            // Release a completed job entry.
            free(temp);

            if (prev == NULL)
                temp = head;
            else
                temp = prev->link;
        }
        else
        {
            printf("[%d] %s\n", temp->child_pid, temp->process_name);

            prev = temp;
            temp = temp->link;
        }
    }
}
