#include "minishell.h"

int	ft_pwd()
{
	char	*wd;

	wd = getcwd(NULL, 0);
	printf("%s\n", wd);
	free(wd);
	return (0);
}