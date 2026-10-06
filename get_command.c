/*
 * Author       : Kavya Hugar
 * Project      : MiniShell - Linux Command Line Interpreter
 * File         : get_command.c
 * Description  : Extracts the first word from the entered command line.
 *                Stops parsing at whitespace or the end of input.
 *                Returns a dynamically allocated command name.
 * Sample Input : "ls -l"
 * Sample Output: "ls"
 */

#include"minishell.h"
char *get_command(char *input_string)
{
    char *command;
    int i = 0;

    // Allocate memory for the extracted command.
    command = malloc(30 * sizeof(char));

    while (input_string[i] != ' ' &&
           input_string[i] != '\0' &&
           input_string[i] != '\n')
    {
        command[i] = input_string[i];
        i++;
    }

    command[i] = '\0';

    return command;
}
