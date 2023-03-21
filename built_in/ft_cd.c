#include "include/minishell.h"

void ft_cd(t_data *parsing_data)
{
	int ret_val;
	t_env *temp;

	ret_val = chdir(parsing_data->argv[1]);
	temp = g_global.custom_env;
	if (!ret_val)
	{
		while (temp)
		{
			if (!ft_strcmp(temp->key, "PWD"))
			{
				free(temp->value);
				temp->value = getcwd(NULL, 500); // getcwd함수의 buffer인자에 null을 넣을 경우 malloc으로 메모리 할당 후 문자열 반환
				break ;
			}
			temp = temp->next;
		}
		printf("Directory changed successfully.\n");
	}
	else
		printf("Failed to change directory.\n");
}