/*
 * Author       : Kavya Hugar
 * Project      : MiniShell - Linux Command Line Interpreter
 * File         : delete_first.c
 * Description  : Finds a job by its child process ID.
 *                Removes the matching node from the linked job list.
 *                Releases the memory allocated for that job.
 * Sample Input : delete_job(child_pid)
 * Sample Output: Matching job removed from list
 */

#include "minishell.h"

void delete_job(int child_pid)
{
    struct node *temp = head;
    struct node *prev = NULL;

    // Search the job list for the given PID.
    while (temp != NULL)
    {
        if (temp->child_pid == child_pid)
        {
            if (prev == NULL)
                head = temp->link;
            else
                prev->link = temp->link;

            // Free the removed job node.
            free(temp);
            return;
        }

        prev = temp;
        temp = temp->link;
    }
}
