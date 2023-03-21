#include "include/minishell.h"

void	pwd()
{
	char	*wd;

	wd = getcwd(NULL, 500);
	printf("%s\n", wd);
	free(wd);
}