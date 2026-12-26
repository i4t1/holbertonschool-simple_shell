#include "shell.h"

/**
 * execute_command - Execute external command
 * @args: Command arguments
 * @name: Shell name
 * @number: Command number
 *
 * Return: Exit status
 */
int execute_command(char **args, char *name, int number)
{
	pid_t pid;
	int status;
	char *path;

	path = find_path(args[0]);
	if (!path)
	{
		fprintf(stderr, "%s: %d: %s: not found\n",
			name, number, args[0]);
		return (127);
	}
	pid = fork();
	if (pid == -1)
	{
		free(path);
		return (1);
	}
	if (pid == 0)
	{
		execve(path, args, environ);
		perror(name);
		free(path);
		_exit(126);
	}
	free(path);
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
	char *line = NULL, **args;
	size_t len = 0;
	int builtin, status = 0, number = 0;

	(void)argc;
	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "$ ", 2);
		if (getline(&line, &len, stdin) == -1)
			break;
		number++;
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
			status = execute_command(args, argv[0], number);
		else
			status = 0;
		free(args);
	}
	free(line);
	return (status);
}
