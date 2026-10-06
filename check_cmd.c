/*
 * Author       : Kavya Hugar
 * Project      : MiniShell - Linux Command Line Interpreter
 * File         : check_cmd.c
 * Description  : Checks whether an entered command is built-in or external.
 *                Compares command names with the supported command lists.
 *                Returns a classification for command dispatch.
 * Sample Input : pwd
 * Sample Output: BUILTIN (classification 1)
 */

#include"minishell.h"
int check_command_type(char *command)
{
    char *internal_commands[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
						"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
						"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help","jobs","fg","bg", NULL};

    int i = 0;

    // Compare against known built-in commands.
    while (internal_commands[i] != NULL)
    {
        if (strcmp(command, internal_commands[i]) == 0)
        {
            return BUILTIN;
        }

        i++;
    }

    i = 0;

    // Compare against loaded external commands.
    while (external_commands[i] != NULL)
    {
        if (strcmp(command, external_commands[i]) == 0)
        {
            return EXTERNAL;
        }

        i++;
    }

    return NO_COMMAND;
}
