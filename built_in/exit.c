#include "include/minishell.h"

void	ft_exit(t_data *parsing_data)
{
	if (parsing_data->argv[1])
	{
		printf("exit %d\n", ft_atoi(parsing_data->argv[1]));
		exit(ft_atoi(parsing_data->argv[1]));
	}
	else
	{
		printf("exit \n");
		exit(errno);
	}
}

