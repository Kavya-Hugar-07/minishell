/*
 * Author       : Kavya Hugar
 * Project      : MiniShell - Linux Command Line Interpreter
 * File         : insert_job.c
 * Description  : Creates a new node for a stopped child process.
 *                Stores its process name and process identifier.
 *                Appends the node to the linked list of jobs.
 * Sample Input : insert_job("sleep 30", pid)
 * Sample Output: <job added to list>
 */

#include "minishell.h"

void insert_job(char *process_name, int child_pid)
{
    struct node *new;
    // Allocate memory for a new job entry.
    new = malloc(sizeof(struct node));
    if (new == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }
    strcpy(new->process_name, process_name);
    new->child_pid = child_pid;
    new->link = NULL;

    // Insert as the first job if the list is empty.
    if (head == NULL)
    {
        head = new;
    }
    else
    {
        struct node *temp = head;
        while (temp->link != NULL)
        {
            temp = temp->link;
        }
        temp->link = new;
    }
}
