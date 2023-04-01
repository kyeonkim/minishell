/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_check.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/04/01 15:18:35 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/04/01 15:21:12 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_check_env_dollar(t_temp *p, char *ft_env)
{
	int		i;

	i = 0;
	while (ft_env[i])
	{
		if (ft_env[i] == '$')
		{
			if (!ft_env[i + 1])
			{
				if (p->is_quote == 1)
					return (1);
				if (!p->next)
					return (1);
			}
		}
		i++;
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
		if (flag == 1 && p->next && !p->argv && g_exit_state != 258)
		{
			ft_putstr_fd("minishell: ", 2);
			ft_putstr_fd("syntax error near unexpected token '|'\n", 2);
			t_data_lstclear(&p_data);
			return (NULL);
		}
		else if (flag == 1 && p->rd)
		{
			ft_putstr_fd("minishell: ", 2);
			ft_putstr_fd("syntax error near unexpected token 'newline'\n", 2);
			t_data_lstclear(&p_data);
			return (NULL);
		}
		p = p->next;
	}
	return (p_data);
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
			while (line[i] && ft_is_space(line[i]))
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

int	ft_check_quote(char *line)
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
