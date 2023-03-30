/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   make_parse_arg.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.kr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/29 15:15:52 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/03/30 17:50:35 by kyeonkim         ###   ########seoul.kr  */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_parse *ft_make_parse_arg(t_parse *parse_node, char *str, int start, int i)
{
	t_parse *new_parse_node;

	while (str[i])
	{
		while (str[i] && str[i] == ' ')
			i++;
		while (str[i] && str[i] != ' ' && str[i] != '<' && str[i] != '>')
		{
			if (str[i] == '\'' || str[i] == '\"')
				i = ft_loop_quote(str, i);
			i++;
		}
		if (start == i && (str[i] == '<' || str[i] == '>'))
			i = ft_loop_redirection(str, i);
		new_parse_node = t_parse_lstnew(ft_substr(str, start, i - start));
		if (!new_parse_node)
			return (parse_node);
		t_parse_lstadd_back(&parse_node, new_parse_node);
		start = ft_loop_start(str, i);
		i = start;
	}
	return (parse_node);
}

int ft_loop_start(char *str, int i)
{
	while (str[i] && str[i] == ' ')
		i++;
	return (i);
}

int ft_loop_redirection(char *str, int i)
{
	i += 1;
	while (str[i] && (str[i] == '<' || str[i] == '>'))
		i++;
	return (i);
}

int ft_loop_quote(char *str, int i)
{
	char quote_type;

	quote_type = '\'';
	if (str[i] == '\"')
		quote_type = '\"';
	i += 1;
	while (str[i] && str[i] != quote_type)
		i++;
	return (i);
}
