#include "minishell.h"

// ft_env 일 때는 =이 있는 것만 포함하여 출력해야함.
int	ft_env(t_env *custom_env)
{
	t_env *temp;

	temp = custom_env;
	while (temp)
	{
		if (temp->key && ft_strchr(temp->content, '='))
			printf("%s\n", temp->content);
		temp = temp->next;
	}
	return (0);
}