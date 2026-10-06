/*
 * Author       : Kavya Hugar
 * Project      : MiniShell - Linux Command Line Interpreter
 * File         : copy_change.c
 * Description  : Removes the trailing newline from the input string.
 *                Prepares the command for accurate string comparison.
 *                Preserves the remaining input characters.
 * Sample Input : "pwd\n"
 * Sample Output: "pwd"
 */

#include "minishell.h"

void copy_change(char *prompt, char *input_string)
{
    int i = 0;

    while (input_string[i] != '\0')
    {
        if (input_string[i] == '\n')
        {
            input_string[i] = '\0';
            break; 
        }
        i++;
    }
}
