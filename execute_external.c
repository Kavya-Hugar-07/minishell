/*
 * Author       : Kavya Hugar
 * Project      : MiniShell - Linux Command Line Interpreter
 * File         : execute_external.c
 * Description  : Splits external command text into arguments and pipe separators.
 *                Runs a command with execvp when no pipe is present.
 *                Delegates piped commands to the pipeline handler.
 * Sample Input : ls -l
 * Sample Output: <directory listing>
 */

#include "minishell.h"

void execute_external_cmd(char *input_string)
{
    char *cmd_with_options[20];
    char command[50];
    
    int i = 0;
    int j = 0;
    int count = 0;
    int pipe_count = 0;

    // Tokenize the command line character by character.
    while (input_string[i] != '\0')
    {
        if (input_string[i] == ' ')
        {
            if (j != 0)
            {
                command[j] = '\0';

                cmd_with_options[count] =
                    malloc(strlen(command) + 1);

                strcpy(cmd_with_options[count], command);

                count++;
                j = 0;
            }
        }

        else if (input_string[i] == '|')
{
    if (j != 0)
    {
        command[j] = '\0';

        cmd_with_options[count] =
            malloc(strlen(command) + 1);

        strcpy(cmd_with_options[count], command);

        count++;
        j = 0;
    }

    cmd_with_options[count] = malloc(2);
    strcpy(cmd_with_options[count], "|");
    count++;

    // Count pipe separators to detect a pipeline.
    pipe_count++;
}
        else if (input_string[i] != '\n')
        {
            command[j] = input_string[i];
            j++;
        }

        i++;
    }

    if (j != 0)
    {
        command[j] = '\0';

        cmd_with_options[count] =
            malloc(strlen(command) + 1);

        strcpy(cmd_with_options[count], command);

        count++;
    }

    // Terminate the argument array for execvp.
    cmd_with_options[count] = NULL;

    if (pipe_count > 0)
    {
        // Run the parsed command pipeline.
        n_pipes(cmd_with_options, pipe_count);
    }
    else
    {
        // Replace the child process image with the requested program.
        execvp(cmd_with_options[0], cmd_with_options);
    }
}
