#include "include/minishell.h"

void ft_check_oldpwd()
{
	t_env *temp;
	int flag;

	temp = g_global.custom_env;
	flag = 0;
	while (temp)
	{
		if (!ft_strcmp(temp->key, "OLDPWD"))
		{
			flag = 1;
			break;
		}
		temp = temp->next;
	}
	if (!flag)
	{
		temp = env_lstnew(ft_strjoin("OLDPWD", "="));
		env_lstadd_back(&g_global.custom_env, temp);
	}
}

int ft_find_home()
{
	t_env *temp;

	temp = g_global.custom_env;
	while (temp)
	{
		if (!ft_strcmp(temp->key, "HOME"))
			return (1);
		temp = temp->next;
	}
	return (0);
}

int ft_set_home(t_data *parsing_data)
{
	if (!ft_find_home())
	{
		ft_putstr_fd("HOME not set\n", STDERR_FILENO);
		g_global.status = 1;
		return (1);
	}
	else
	{
		free(parsing_data->argv[1]);
		parsing_data->argv[1] = ft_strdup("/Users/ldw");
	}
	return (0);
}

void ft_search_key(char *origin_wd)
{
	t_env *temp;

	temp = g_global.custom_env;
	while (temp)
	{
		if (!ft_strcmp(temp->key, "PWD"))
		{
			free(temp->value);
			temp->value = getcwd(NULL, 0); // getcwd함수의 buffer인자에 null을 넣을 경우 malloc으로 메모리 할당 후 문자열 반환
			temp->content = ft_strjoin(temp->key, "=");
			temp->content = ft_strjoin(temp->content, temp->value);
		}
		else if (!ft_strcmp(temp->key, "OLDPWD"))
		{
			if (temp->value)
				free(temp->value);
			temp->value = origin_wd;
			temp->content = ft_strjoin(temp->key, "=");
			temp->content = ft_strjoin(temp->content, temp->value);
		}
		temp = temp->next;
	}
}

void ft_cd(t_data *parsing_data)
{
	char *origin_wd;

	ft_check_oldpwd();
	origin_wd = getcwd(NULL, 0);
	if ((parsing_data->argv[1] && !ft_strcmp(parsing_data->argv[1], "~")) || !parsing_data->argv[1])
	{
		if (ft_set_home(parsing_data))
			return ;
	}
	if (!chdir(parsing_data->argv[1]))
		ft_search_key(origin_wd);
	else
	{
		if (!ft_strcmp(parsing_data->argv[1], "$HOME"))
			ft_putstr_fd("bash: cd: HOME not set\n", STDERR_FILENO);
		else
		{
			ft_putstr_fd("bash: cd: ", STDERR_FILENO);
			ft_putstr_fd(parsing_data->argv[1], STDERR_FILENO);
			ft_putstr_fd(": No such file or directory\n", STDERR_FILENO);
		}
		g_global.status = 1;
	}
	free(parsing_data->argv[1]);
}