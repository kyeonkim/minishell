#include "minishell.h"

/*
error message defined by user
- command not found
- syntax error
*/

void ft_defined_error(char *error_message, char *arg)
{
	write(STDERR_FILENO, error_message, ft_strlen(error_message));
	if (arg)
	{
		write(STDERR_FILENO, "\'", 1);
		write(STDERR_FILENO, arg, ft_strlen(arg));
		write(STDERR_FILENO, "\'", 1);
		write(STDERR_FILENO, "\n", 1);
		if (ft_strcmp(arg, "newline"))
			free(arg);
	}
	else
		write(STDERR_FILENO, "\'newline\'\n", ft_strlen("\'newline\'\n"));
}

void ft_standard_error(char *argv)
{
	perror(argv);
}
