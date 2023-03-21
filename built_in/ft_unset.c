#include "../include/minishell.h"

void ft_unset(t_data *parsing_data)
{
	t_env 	*temp;
	t_env	*deleted_node;
	int		i;

	i = 1;
	while (parsing_data->argv[i])
	{
		temp = g_global.custom_env;
		while (temp)
		{
			if (temp->next && !ft_strcmp(temp->next->key, parsing_data->argv[i]))
			{
				deleted_node = temp->next;
				temp->next = temp->next->next;
				ft_free_env(deleted_node);
				break ;
			}
			temp = temp->next;
		}
		i++;
	}
}