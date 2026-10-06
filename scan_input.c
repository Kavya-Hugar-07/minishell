/*
 * Author       : Kavya Hugar
 * Project      : MiniShell - Linux Command Line Interpreter
 * File         : scan_input.c
 * Description  : Reads commands from the user and supports custom prompt updates.
 *                Identifies built-in and external commands for execution.
 *                Manages foreground child processes and stopped jobs.
 * Sample Input : PS1=mysh$
 * Sample Output: mysh$
 */

#include "minishell.h"

void scan_input(char *prompt, char *input_string)
{
    // Keep accepting commands until the shell exits.
    while (1)
    {
        printf("%s", prompt);

        memset(input_string, '\0', 100);

        // Read one input line, including spaces.
        fgets(input_string, 100, stdin);

        // Remove the newline from the input.
        copy_change(prompt, input_string);

        // Allow the user to change the prompt.
        if (strncmp(input_string, "PS1=", 4) == 0)
        {
            strcpy(prompt, input_string + 4);
        }
        else
        {
            char *command;
            int type;

            // Extract the command name for classification.
            command = get_command(input_string);

            // Determine whether the command is built-in or external.
            type = check_command_type(command);

            if (type == BUILTIN)
            {
                execute_internal_commands(input_string);
            }
            else if (type == EXTERNAL)
            {
              //  printf("After wait, head = %p\n", (void *)head);
                // Create a child process to run the external command.
                pid = fork();

                if (pid == -1)
                {
                    printf("Fork failed\n");
                }
                else if (pid == 0)
                {
                    // Restore default Ctrl+C handling inside the child.
                    signal(SIGINT, SIG_DFL);
                    signal(SIGTSTP, SIG_DFL);

                    execute_external_cmd(input_string);

                    exit(0);
                }
                else
                {
                    int status;

                    // Wait for child termination or suspension.
                    if (waitpid(pid, &status, WUNTRACED) > 0)
                    {
                        //printf("After wait, head = %p\n", (void *)head);
                        // Track a child suspended by a stop signal.
                        if (WIFSTOPPED(status))
                        {
                            printf("\n[%d] stopped\n", pid);

                            insert_job(input_string, pid);
                        }
                    }
                }
            }
            else
            {
                printf("Command not found\n");
            }

            // Release the allocated command name.
            free(command);
        }
    }
}
