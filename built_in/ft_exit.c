#include "include/minishell.h"

void	ft_exit(t_data *parsing_data)
{
	if (parsing_data && parsing_data->argv[1])
	{
		printf("exit \n");
		exit(ft_atoi(parsing_data->argv[1]));
	}
	else
	{
		printf("exit \n");
		exit(errno);
	}
}
