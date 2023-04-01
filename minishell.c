/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/02 11:36:23 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/04/01 17:10:20 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_state;

int	main(int argc, char *argv[], char **env)
{
	char	*line;
	t_data	*parsing_data;
	int		size;
	t_env	*custom_env;

	custom_env = NULL;
	init(argc, argv, env, &custom_env);
	while (1)
	{
		signal(SIGINT, sig_handler);
		ft_set_termios();
		line = ft_get_line(custom_env);
		parsing_data = ft_parsing_process(line, custom_env);
		parsing_data = ft_check_syntax(parsing_data);
		free(line);
		if (!parsing_data)
			continue ;
		size = t_data_lstsize(parsing_data);
		if (size == 1 && ft_check_built_in(parsing_data))
			ft_excute_built_in(parsing_data, custom_env);
		else
			ft_excute(parsing_data, size, custom_env);
		t_data_lstclear(&parsing_data);
	}
	exit(0);
}

void	init(int argc, char **argv, char **env, t_env **custom_env)
{
	(void)argc;
	(void)argv;
	while (*env)
		env_lstadd_back(custom_env, env_lstnew(*env++));
	signal(SIGQUIT, SIG_IGN);
}

void	ft_wait_process(int size, pid_t pid)
{
	int	flag;

	flag = 0;
	while (size--)
		ft_wait(pid, &flag);
}

char	*ft_get_line(t_env *envp)
{
	char	*line;

	line = readline("minishell$ ");
	if (!line)
	{
		ft_putstr_fd("\x1b[1A", STDOUT_FILENO);
		ft_putstr_fd("\033[11C", STDOUT_FILENO);
		t_env_lstclear(&envp);
		ft_exit(NULL);
	}
	if (!(*line))
	{
		free(line);
		return (NULL);
	}
	if (line)
		add_history(line);
	return (line);
}

t_data	*ft_parsing_process(char *line, t_env *envp)
{
	t_data	*parsing_node;
	t_data	*p;

	if (!line)
		return (NULL);
	if (ft_check_quote(line))
		return (NULL);
	parsing_node = NULL;
	parsing_node = ft_parsing_pipe(line, parsing_node, 0);
	parsing_node = ft_check_pipe(line, parsing_node);
	p = parsing_node;
	while (p)
	{
		p = ft_parse(p, envp);
		if (!p)
		{
			t_data_lstclear(&parsing_node);
			return (NULL);
		}
		p = p->next;
	}
	parsing_node = ft_path(parsing_node, envp);
	return (parsing_node);
}
