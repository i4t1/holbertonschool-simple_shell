#include "shell.h"

/**
 * find_path - Find executable command
 * @cmd: Command name
 *
 * Return: Executable path or NULL
 */
char *find_path(char *cmd)
{
	char *path, *copy, *dir, *full;
	size_t len;
	struct stat st;

	if (strchr(cmd, '/'))
	{
		if (stat(cmd, &st) == 0 && S_ISREG(st.st_mode)
		    && access(cmd, X_OK) == 0)
			return (strdup(cmd));
		return (NULL);
	}

	path = getenv("PATH");
	if (!path)
		return (NULL);
	copy = strdup(path);
	if (!copy)
		return (NULL);

	dir = strtok(copy, ":");
	while (dir)
	{
		len = strlen(dir) + strlen(cmd) + 2;
		full = malloc(len);
		if (!full)
			break;
		strcpy(full, dir);
		strcat(full, "/");
		strcat(full, cmd);

		if (stat(full, &st) == 0 && S_ISREG(st.st_mode)
		    && access(full, X_OK) == 0)
		{
			free(copy);
			return (full);
		}
		free(full);
		dir = strtok(NULL, ":");
	}
	free(copy);
	return (NULL);
}
