# MiniShell

A small Linux command line interpreter in C. It uses processes, pipes and signals to run commands like a normal shell.

## Features

- Built-in commands: `cd`, `pwd`, `exit`, `jobs`, `fg` and `bg`
- `echo $$` and `echo $SHELL`
- External commands listed in `external_cmds.txt`
- Pipes, for example `ls | wc -l`
- Custom prompt with `PS1=mysh$`
- Ctrl+C and Ctrl+Z handling, with a list of stopped jobs

## Project structure

```text
minishell/
├── main.c                     Starts the shell and sets up signals
├── scan_input.c               Reads input and runs the command loop
├── copy_change.c              Removes the newline from input
├── get_command.c              Gets the command name
├── check_cmd.c                Built-in or external command check
├── execute_internal.c         Runs built-in commands
├── echo.c                     Handles the echo options
├── execute_external.c         Runs external commands
├── extract_external_cmds.c    Loads the external command list
├── n_pipes.c                  Runs piped commands
├── signal_handler.c           Handles Ctrl+C, Ctrl+Z and child exit
├── insert_job.c               Adds a stopped job
├── delete_first.c             Removes a finished job
├── print.c                    Prints the job list
├── minishell.h                Shared declarations
├── external_cmds.txt          Supported external commands
└── README.md
```

## Build and run

Needs Linux and GCC. Run it from this folder so it can find `external_cmds.txt`.

```bash
gcc *.c -o minishell
./minishell
```

## Terminal preview

```text
minishell$pwd
/home/user/minishell
minishell$cat external_cmds.txt | sort | head -3
bash
bunzip2
busybox
minishell$foo
Command not found
minishell$PS1=mysh$
mysh$cd /
mysh$pwd
/
mysh$exit
```

## Author

Kavya S Hugar
