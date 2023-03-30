/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   make_parse_type.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.kr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/29 15:17:43 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/03/30 20:20:21 by kyeonkim         ###   ########seoul.kr  */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_parse *ft_insert_parse_type(t_parse *parse_node)
{
	t_parse *p;
	int type;

	p = parse_node;
	while (p)
	{
		type = ft_get_parse_node_type(p->arg);
		p->type = type;
		if (!type && !ft_validate_arg(p->arg))
		{
			ft_defined_error("bash: syntax error near unexpected token ", ft_make_err_arg(p->arg));
			g_exit_state = 258;
			return (NULL);
		}
		p = p->next;
	}
	return (parse_node);
}

// t_parse *ft_insert_parse_type(t_parse *parse_node)
// {
// 	t_parse *p;
// 	int type;

// 	p = parse_node;
// 	while (p)
// 	{
// 		type = ft_get_parse_node_type(p->arg);
// 		p->type = type;
// 		if (type)
// 		{
// 			p = p->next;
// 			if (!p)
// 			{
// 				// ft_defined_error("bash: syntax error near unexpected token ", NULL);
// 				return (NULL);
// 			}
// 		}
// 		else
// 		{
// 			if (!ft_validate_arg(p->arg))
// 			{
// 				ft_defined_error("bash: syntax error near unexpected token ", ft_make_err_arg(p->arg));
// 				return (NULL);
// 			}
// 		}
// 		p = p->next;
// 	}
// 	return (parse_node);
// }

int ft_get_parse_node_type(char *str)
{
	if (!ft_strcmp(str, "<"))
		return (t_IN);
	else if (!ft_strcmp(str, ">"))
		return (t_OUT);
	else if (!ft_strcmp(str, ">>"))
		return (t_APPEND);
	else if (!ft_strcmp(str, "<<"))
		return (t_HEREDOC);
	else
		return (CMD);
}