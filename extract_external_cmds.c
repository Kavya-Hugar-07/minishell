/*
 * Author       : Kavya Hugar
 * Project      : MiniShell - Linux Command Line Interpreter
 * File         : extract_external_cmds.c
 * Description  : Reads known external command names from a text file.
 *                Allocates memory to store each command name.
 *                Builds a null-terminated list for command classification.
 * Sample Input : external_cmds.txt
 * Sample Output: <loaded command names>
 */

#include "minishell.h"

void extract_external_commands(char **external_commands)
{
    FILE *fptr;
    char command[20];
    int i = 0;

    // Open the command list file in read mode.
    fptr = fopen("external_cmds.txt", "r");

    if (fptr == NULL)
    {
        printf("File not found\n");
        return;
    }

    // Read each command name from the file.
    while (fscanf(fptr, "%s", command) != EOF)
    {
        external_commands[i] =
            // Allocate storage for the command name.
            malloc(strlen(command) + 1);

        strcpy(external_commands[i], command);

        i++;
    }

    external_commands[i] = NULL;

    // Close the command list file.
    fclose(fptr);
}
