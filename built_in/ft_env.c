#include "../include/minishell.h"

// ft_env 일 때는 =이 있는 것만 포함하여 출력해야함.
void ft_env()
{
	t_env *temp;

	temp = g_global.custom_env;
	while (temp)
	{
		if (temp->key && temp->value)
		{
			printf("%s", temp->key);
			printf("=");
			printf("%s\n", temp->value);
		}
		temp = temp->next;
	}
}