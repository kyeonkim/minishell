#include "include/minishell.h"

void	ft_pwd()
{
	char	*wd;

	wd = getcwd(NULL, 500);
	printf("%s\n", wd);
	free(wd);
}