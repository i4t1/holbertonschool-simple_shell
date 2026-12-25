#include "shell.h"

/**
 * handle_builtin - Handle built-in commands
 * @args: Command arguments
 *
 * Return: 1 for exit, 2 for env, 0 otherwise
 */
int handle_builtin(char **args)
{
	int i;

	if (!args || !args[0])
		return (0);

	if (strcmp(args[0], "exit") == 0)
		return (1);

	if (strcmp(args[0], "env") == 0)
	{
		for (i = 0; environ[i]; i++)
			puts(environ[i]);

		return (2);
	}

	return (0);
}
