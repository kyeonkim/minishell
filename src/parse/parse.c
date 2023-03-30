/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.kr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/23 17:54:30 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/03/30 01:10:55 by kyeonkim         ###   ########seoul.kr  */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_data *ft_parse(char *str, t_env *envp)
{
	t_data *new_parsing_node;
	t_parse *parse_node;

	new_parsing_node = ft_new_parsing_node();
	if (!new_parsing_node)
		return (NULL);
	parse_node = ft_make_parse_node(str);
	parse_node = ft_quota_env_convert(parse_node, envp);
	if (!parse_node)
	{
		free(new_parsing_node);
		return (NULL);
	}
	if (ft_strchr(str, '<') || ft_strchr(str, '>'))
		new_parsing_node = ft_process_redirection(new_parsing_node, parse_node);
	if (!new_parsing_node)
	{
		free(new_parsing_node);
		return (NULL);
	}
	new_parsing_node->argv = ft_make_argv(parse_node);
	t_parse_lstclear(&parse_node);
	return (new_parsing_node);
}

t_parse *ft_make_parse_node(char *str)
{
	t_parse *parse_node;

	parse_node = NULL;
	parse_node = ft_make_parse_arg(parse_node, str, 0, 0);
	parse_node = ft_insert_parse_type(parse_node);
	return (parse_node);
}

t_parse *ft_quota_env_convert(t_parse *parse_node, t_env *envp)
{
	t_parse *p;
	t_temp *head;

	head = NULL;
	p = parse_node;
	while (p)
	{
		head = ft_divied_quote(p->arg, head);
		head = ft_find_env(head, envp);
		free(p->arg);
		p->arg = ft_create_new_argv(head);
		t_temp_lst_clear(&head);
		p = p->next;
	}
	return (parse_node);
}

t_data *ft_process_redirection(t_data *new_parsing_node, t_parse *parse_node)
{
	t_parse *p;
	t_rd *new_rd_node;

	p = parse_node;
	while (p)
	{
		if (p->type)
		{
			if (p->type == HEREDOC)
				new_parsing_node->is_heredoc = 1;
			new_rd_node = t_rd_lstnew(p);
			t_rd_lstadd_back(&new_parsing_node->rd, new_rd_node);
			p = p->next->next;
		}
		else
			p = p->next;
	}
	return (new_parsing_node);
}

char **ft_make_argv(t_parse *parse_node)
{
	t_parse *p;
	char **new_argv;
	int lst_size;

	lst_size = t_parse_lstsize(parse_node);
	if (!lst_size)
		return (0);
	new_argv = (char **)malloc(sizeof(char *) * (lst_size + 1));
	if (!new_argv)
		return (NULL);
	p = parse_node;
	lst_size = 0;
	while (p)
	{
		if (p->type)
			p = p->next->next;
		else
		{
			new_argv[lst_size++] = ft_strdup(p->arg);
			p = p->next;
		}
	}
	new_argv[lst_size] = NULL;
	return (new_argv);
}
