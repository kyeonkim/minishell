/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/02 11:36:23 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/03/23 18:14:20 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/minishell.h"

// 사용하려면 명령어(awk) 쪽으로 넘어갈 때 없애도록 사용해야함. (ft_echo 로는 그대로 넘겨줘야 함.)
t_data *check_single_quote(t_data *parsing_data)
{
	t_data *temp;
	int i;

	temp = parsing_data;
	while (temp)
	{
		i = 0;
		while (&(temp->argv[i]) && temp->argv[i])
		{
			if (temp->argv[i][0] == '\'' && temp->argv[i][ft_strlen(temp->argv[i]) - 1] == '\'')
				temp->argv[i] = ft_substr(temp->argv[i], 1, ft_strlen(temp->argv[i]) - 2);
			i++;
		}
		temp = temp->next;
	}
	return (parsing_data);
}

int lstsize(t_data *lst)
{
	int count;

	count = 0;
	while (lst)
	{
		count++;
		lst = lst->next;
	}
	return (count);
}

void ft_wait(int size)
{
	int state;

	while (size--)
	{
		wait(&state);
		g_global.status = state;
		// perror(NULL);
		// printf("errno : %d\n", errno);
		// printf("state : %d\n", state);
	}
}

void tolower_env(char *str)
{
	while (*str)
	{
		if (*str >= 'A' && *str <= 'Z')
			*str += 32;
		str++;
	}
}

void built_in(t_data *parsing_data)
{
	char *str;

	// 대소문자 구분 X : ft_echo, ft_pwd, ft_env
	str = ft_strdup(parsing_data->argv[0]);
	tolower_env(str);
	if (!ft_strcmp(parsing_data->argv[0], "ft_export"))
		ft_export(parsing_data);
	else if (!ft_strcmp(str, "ft_env"))
		ft_env();
	else if (!ft_strcmp(str, "ft_echo"))
		ft_echo(parsing_data);
	else if (!ft_strcmp(parsing_data->argv[0], "ft_cd"))
		ft_cd(parsing_data);
	else if (!ft_strcmp(parsing_data->argv[0], "exit"))
		ft_exit(parsing_data); // 터미널에서 exit은 정수 인자를 하나 받을 수 있음 (없어도 실행 됨)
	else if (!ft_strcmp(str, "ft_pwd"))
		ft_pwd();
	else if (!ft_strcmp(parsing_data->argv[0], "ft_unset"))
		ft_unset(parsing_data);
	free(str);
}

int check_builtin(t_data *parsing_data)
{
	char *str;

	str = ft_strdup(parsing_data->argv[0]);
	tolower_env(str);
	if (!ft_strcmp(parsing_data->argv[0], "ft_export"))
		return (1);
	else if (!ft_strcmp(str, "ft_env"))
		return (1);
	else if (!ft_strcmp(str, "ft_echo"))
		return (1);
	else if (!ft_strcmp(parsing_data->argv[0], "ft_cd"))
		return (1);
	else if (!ft_strcmp(parsing_data->argv[0], "exit"))
		return (1);
	else if (!ft_strcmp(str, "ft_pwd"))
		return (1);
	else if (!ft_strcmp(parsing_data->argv[0], "ft_unset"))
		return (1);
	free(str);
	return (0);
}

// void	test_print()
// {
// 	t_env *temp;

// 	temp = g_global.custom_env;
// 	while (temp)
// 	{
// 		printf("temp : %s", temp->key);
// 		printf("=");
// 		printf("%s\n", temp->value);
// 		temp = temp->next;
// 	}
// }

int main(int argc, char *argv[], char **env)
{
	char *line;
	t_data *parsing_data;

	(void)argc;
	(void)argv;
	while (*env)
		env_lstadd_back(&g_global.custom_env, env_lstnew(*env++));
	while (1)
	{
		line = ft_get_line();
		parsing_data = ft_parsing_process(line);
		free(line);
		if (!parsing_data)
			continue;
		test_print_cmd(parsing_data);
		// test_print_redirection(parsing_data);
		// if (check_builtin(parsing_data))
		// 	built_in(parsing_data);
		// parsing_data = check_single_quote(parsing_data);
		// else
		// {
		// 	if (parsing_data && parsing_data->argv)
		// 		ft_make_path(parsing_data);
		// 	ft_excute(parsing_data, lstsize(parsing_data));
		// }
		// ft_wait(lstsize(parsing_data));
	}
	return (0);
}