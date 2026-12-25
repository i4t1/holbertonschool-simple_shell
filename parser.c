#include "shell.h"

/**
 * split_line - Split input into arguments
 * @line: Input string
 *
 * Return: Array of arguments or NULL
 */
char **split_line(char *line)
{
	char **args;
	char *token;
	size_t i = 0;

	if (!line)
		return (NULL);

	args = malloc((strlen(line) + 1) * sizeof(char *));
	if (!args)
		return (NULL);

	token = strtok(line, " \t\r\n");

	while (token)
	{
		args[i++] = token;
		token = strtok(NULL, " \t\r\n");
	}

	args[i] = NULL;

	return (args);
}
