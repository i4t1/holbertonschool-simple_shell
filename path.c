#include "shell.h"

/**
 * is_executable - Check executable file
 * @path: File path
 *
 * Return: 1 if executable, otherwise 0
 */
static int is_executable(char *path)
{
	struct stat st;

	return (stat(path, &st) == 0 &&
		S_ISREG(st.st_mode) && access(path, X_OK) == 0);
}

/**
 * build_path - Build command path
 * @dir: Directory
 * @cmd: Command
 *
 * Return: Allocated path or NULL
 */
static char *build_path(char *dir, char *cmd)
{
	char *full;

	full = malloc(strlen(dir) + strlen(cmd) + 2);
	if (!full)
		return (NULL);
	strcpy(full, dir);
	strcat(full, "/");
	strcat(full, cmd);
	return (full);
}

/**
 * find_path - Find executable command
 * @cmd: Command name
 *
 * Return: Executable path or NULL
 */
char *find_path(char *cmd)
{
	char *path, *copy, *dir, *full;

	if (strchr(cmd, '/'))
		return (is_executable(cmd) ? strdup(cmd) : NULL);
	path = getenv("PATH");
	if (!path)
		return (NULL);
	copy = strdup(path);
	if (!copy)
		return (NULL);
	dir = strtok(copy, ":");
	while (dir)
	{
		full = build_path(dir, cmd);
		if (!full)
			break;
		if (is_executable(full))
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
