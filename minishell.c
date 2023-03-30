/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.kr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/02 11:36:23 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/03/31 01:55:48 by kyeonkim         ###   ########seoul.kr  */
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

int		ft_syntax_is_flag(t_rd *rd)
{
	t_rd	*p;

	p = rd;
	if (!p)
		return (1);
	while (p)
	{
		if (!p->argument)
			return (1);
		p = p->next;
	}
	return (0);
}

t_data	*ft_check_syntax(t_data *p_data)
{
	t_data	*p;
	int		flag;

	flag = 0;
	p = p_data;
	while (p)
	{
		flag = ft_syntax_is_flag(p->rd);
		if (flag == 1 && p->next && !p->argv)
		{
			ft_putstr_fd("bash: syntax error near unexpected token '|'\n", 2);
			return (NULL);
		}
		else if (flag == 1 && p->rd)
		{
			ft_putstr_fd("bash: syntax error near unexpected token 'newline'\n", 2);
			return (NULL);
		}
		p = p->next;
	}
	return (p_data);
}

int main(int argc, char *argv[], char **env)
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
		if (!parsing_data)
			continue ;

		size = t_data_lstsize(parsing_data);
		if (size == 1 && ft_check_built_in(parsing_data))
			ft_excute_built_in(parsing_data, custom_env);
		else
			ft_excute(parsing_data, size, custom_env);
		t_data_lstclear(&parsing_data);
		free(line);
	}
	exit(0);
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

void ft_wait(void)
{
	int status;

	wait(&status);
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
	if (!(*line))
	{
		free(line);
		return (NULL);
	}
	if (line)
		add_history(line);
	return (line);
}

t_data	*ft_parsing_pipe(char *line, t_data *p_node, int start)
{
	t_data	*new_node;
	int		i;
	
	i = 0;
	while (line[i])
	{
		i = ft_loop_start(line, i);
		start = i;
		while (line[i] && line [i] != '|')
		{
			if (line[i] == '\'' || line[i] == '\"')
				i = ft_loop_quote(line, i);
			i++;
		}
		if (i - start || line [i] == '|')
		{
			new_node = ft_new_parsing_node(ft_substr(line, start, i - start));
			if (!new_node)
				return (NULL);
			t_data_lstadd_back(&p_node, new_node);
		}
		if (line[i])
			i++;
	}
	return (p_node);
}

t_data	*ft_check_pipe(char *line, t_data *p_node)
{
	t_data	*new_node;
	int		i;
	
	i = 0;
	while (line[i])
	{
		if (line[i] == '|')
		{
			i++;
			while (line[i] && line[i] == ' ')
				i++;
			if (!line[i])
			{
				new_node = ft_new_parsing_node(NULL);
				if (!new_node)
					return (NULL);
				t_data_lstadd_back(&p_node, new_node);
			}
		}
		if (line[i])
			i++;
	}
	return (p_node);
}

int		ft_check_quote(char *line)
{
	int		i;

	i = 0;
	while (line[i])
	{
		if (line[i] == '\'' || line[i] == '\"')
		{
			i = ft_loop_quote(line, i);
			if (!line[i])
			{
				ft_putstr_fd("bash: syntax error near unexpected token\n", 2);
				return (1);
			}
		}
		i++;
	}
	return (0);
}

t_data *ft_parsing_process(char *line, t_env *envp)
{
	t_data	*parsing_node;
	t_data	*p;

	if (!line)
		return (NULL);
	// 이 부분에서 quote 짝이 맞는지 체크해야함 - kyeonkim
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
	if (parsing_node && parsing_node->argv)
		parsing_node = ft_path(parsing_node);
	return (parsing_node);
}