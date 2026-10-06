/*
 * Author       : Kavya Hugar
 * Project      : MiniShell - Linux Command Line Interpreter
 * File         : n_pipes.c
 * Description  : Executes commands connected by pipe operators.
 *                Uses pipe, fork, and dup2 to redirect standard streams.
 *                Runs each stage using execvp in a child process.
 * Sample Input : ls | wc -l
 * Sample Output: <line count>
 */

#include "minishell.h"

void n_pipes(char **cmd_with_options, int pipe_count)
{
    int fd[2];
    int i = 0;
    int input_fd = 0;
    int status;
    pid_t pid;

    // Process each command stage of the pipeline.
    while (cmd_with_options[i] != NULL)
    {
        if (strcmp(cmd_with_options[i], "|") == 0)
        {
            i++;
            continue;
        }

        char *args[20];
        int j = 0;

        // Process each command stage of the pipeline.
        while (cmd_with_options[i] != NULL &&
               strcmp(cmd_with_options[i], "|") != 0)
        {
            args[j] = cmd_with_options[i];
            j++;
            i++;
        }

        args[j] = NULL;

        if (cmd_with_options[i] != NULL)
        {
            // Create a unidirectional pipe between command stages.
            pipe(fd);

            // Create a process for this pipeline stage.
            pid = fork();

            if (pid == 0)
            {
                if (input_fd != 0)
                {
                    // Connect previous stage output to standard input.
                    dup2(input_fd, STDIN_FILENO);
                    close(input_fd);
                }

                // Send this stage output into the next pipe.
                dup2(fd[1], STDOUT_FILENO);
                close(fd[0]);
                close(fd[1]);

                // Execute this stage with its arguments.
                execvp(args[0], args);
                exit(1);
            }

            close(fd[1]);

            if (input_fd != 0)
                close(input_fd);

            input_fd = fd[0];
        }
        else
        {
            // Create a process for this pipeline stage.
            pid = fork();

            if (pid == 0)
            {
                if (input_fd != 0)
                {
                    // Connect previous stage output to standard input.
                    dup2(input_fd, STDIN_FILENO);
                    close(input_fd);
                }

                // Execute this stage with its arguments.
                execvp(args[0], args);
                exit(1);
            }

            if (input_fd != 0)
                close(input_fd);

            // Wait for the final pipeline stage.
            waitpid(pid, &status, 0);
        }
    }
}
