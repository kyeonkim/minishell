#include "minishell.h"

int	ft_echo(t_data *parsing_data)
{
	int	i;

	i = 1;
	if (parsing_data->argv[1] && !ft_strncmp(parsing_data->argv[1], "-n", 2))
		i = 2;
	while (parsing_data->argv[i])
	{
		if (!ft_strcmp(parsing_data->argv[i], "$?"))
			printf("%d", g_exit_state);
		else
			printf("%s", parsing_data->argv[i]);
		i++;
		if (parsing_data->argv[i])
			printf(" ");
		else if (!parsing_data->argv[i] && ft_strncmp(parsing_data->argv[1], "-n", 2))
			printf("\n");
	}
	return (0);
}