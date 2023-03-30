/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.kr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/02 11:36:23 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/03/29 23:26:58 by kyeonkim         ###   ########seoul.kr  */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_state;

void	init(int argc, char **argv, char **env, t_env **custom_env)
{
	(void)argc;
	(void)argv;
	while (*env)
		env_lstadd_back(custom_env, env_lstnew(*env++));
	signal(SIGQUIT, SIG_IGN);
}

int main(int argc, char *argv[], char **env)
{
	char	*line;
	t_data	*parsing_data;
	int		size;
	struct	termios termios_setting;
	t_env	*custom_env;

	custom_env = NULL;
	init(argc, argv, env, &custom_env);
	while (1)
	{
		signal(SIGINT, sig_handler);
		termios_setting = ft_set_termios();
		line = ft_get_line(custom_env);
		parsing_data = ft_parsing_process(line, custom_env);
		ft_reset_termios(&termios_setting); // needed to be modified in position later
		free(line);
		if (parsing_data && parsing_data->argv)
			parsing_data = ft_path(parsing_data);
		if (!parsing_data)
			continue ;
		size = t_data_lstsize(parsing_data);
		printf("size : %d\n", size);
		if (size == 1 && ft_check_built_in(parsing_data))
			ft_excute_built_in(parsing_data, custom_env);
		else
			ft_excute(parsing_data, size, custom_env);
		ft_wait(t_data_lstsize(parsing_data));
		t_data_lstclear(&parsing_data);
	}
	return (0);
}

int t_data_lstsize(t_data *lst)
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
	int status;

	while (size--)
	{
		// wait(&status);
		waitpid(-1, &status, 0);
		if (WIFEXITED(status))
			g_exit_state = WEXITSTATUS(status);
		else
		{
			if (status == 3)
			{
				printf("Quit: %d\n", status);
				g_exit_state = 131;
			}
			else if (status == 2)
				g_exit_state = 130;
			else
				g_exit_state = status;
		}
	}
}

char *ft_get_line(t_env *envp)
{
	char *line;

	line = readline("minishell> ");
	if (!line)
	{
		ft_putstr_fd("\x1b[1A", STDOUT_FILENO);
		ft_putstr_fd("\033[11C", STDOUT_FILENO);
		t_env_lstclear(&envp);
		ft_exit(NULL);
	}
	if (line)
		add_history(line);
	return (line);
}

t_data *ft_parsing_process(char *line, t_env *envp)
{
	t_data *parsing_node;
	t_data *new_parsing_node;
	char **strs;
	int i;

	if (!(*line))
		return (NULL);
	strs = upd_split(line, '|');
	if (!strs)
		return (NULL);
	parsing_node = NULL;
	i = 0;
	while (strs[i])
	{
		new_parsing_node = ft_parse(strs[i], envp);
		if (!new_parsing_node)
		{
			ft_double_free(strs);
			return (NULL);
		}
		t_data_lstadd_back(&parsing_node, new_parsing_node);
		i++;
	}
	ft_double_free(strs);
	return (parsing_node);
}