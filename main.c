#include "shell.h"

/**
 * main - Entry point of simple shell
 *
 * Return: Exit status
 */
int main(void)
{
	char *line = NULL;
	char **args;
	size_t len = 0;
	int result;

	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "$ ", 2);

		if (getline(&line, &len, stdin) == -1)
			break;

		args = split_line(line);
		if (!args)
		{
			free(line);
			return (1);
		}

		result = handle_builtin(args);
		free(args);

		if (result == 1)
			break;
	}

	free(line);
	return (0);
}
