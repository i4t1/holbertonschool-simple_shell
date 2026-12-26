#include "shell.h"

/**
 * execute_command - Execute an external command
 * @args: Command arguments
 * @name: Program name
 *
 * Return: Exit status
 */
static int execute_command(char **args, char *name)
{
	pid_t pid;
	int status;

	pid = fork();
	if (pid == -1)
	{
		perror(name);
		return (1);
	}
	if (pid == 0)
	{
		execve(args[0], args, environ);
		perror(name);
		_exit(127);
	}
	if (waitpid(pid, &status, 0) == -1)
		return (1);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}

/**
 * main - Entry point of simple shell
 * @argc: Argument count
 * @argv: Argument vector
 *
 * Return: Exit status
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	char **args;
	size_t len = 0;
	int builtin, status = 0;

	(void)argc;
	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "$ ", 2);
		if (getline(&line, &len, stdin) == -1)
			break;
		args = split_line(line);
		if (!args || !args[0])
		{
			free(args);
			continue;
		}
		builtin = handle_builtin(args);
		if (builtin == 1)
		{
			free(args);
			break;
		}
		if (builtin == 0)
			status = execute_command(args, argv[0]);
		else
			status = 0;
		free(args);
	}
	free(line);
	return (status);
}
