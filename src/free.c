
#include "minishell.h"

void ft_double_free(char **argv)
{
	int i;

	i = 0;
	while (argv[i])
	{
		if (argv[i])
			free(argv[i]);
		i++;
	}
	free(argv);
}