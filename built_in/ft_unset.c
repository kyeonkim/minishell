#include "../include/minishell.h"

void ft_unset(t_data *parsing_data)
{
	t_env 	*temp;
	int		i;

	i = 1;
	while (parsing_data->argv[i])
	{
		temp = g_global.custom_env;
		while (temp)
		{
			if (!ft_strcmp(temp->key, parsing_data->argv[i]))
			{
				free(temp->key);
				free(temp->value);
				temp->key = NULL;
				temp->value = NULL;
				break ;
			}
			temp = temp->next;
		}
		i++;
	}
}