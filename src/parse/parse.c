/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.kr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/23 17:54:30 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/03/31 01:12:50 by kyeonkim         ###   ########seoul.kr  */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_data *ft_parse(t_data	*p_node, t_env *envp)
{
	t_parse *parse_node;

	parse_node = ft_make_parse_node(p_node->content);
	parse_node = ft_quota_env_convert(parse_node, envp);
	if (ft_strchr(p_node->content, '<') || ft_strchr(p_node->content, '>'))
		p_node = ft_process_redirection(p_node, parse_node);
	p_node->argv = ft_make_argv(parse_node, t_parse_lstsize(parse_node));
	t_parse_lstclear(&parse_node);
	return (p_node);
}

t_parse *ft_make_parse_node(char *str)
{
	t_parse *parse_node;

	parse_node = NULL;
	if (!str)
		return (NULL);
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
			if (p->next)
				p = p->next->next;
			else
				p = p->next;
		}
		else
			p = p->next;
	}
	return (new_parsing_node);
}

t_parse	*ft_is_redirect_arg(t_parse *p)
{
	if (p->next)
		return (p->next->next);
	else
		return (p->next);
}

char **ft_make_argv(t_parse *parse_node, int lst_size)
{
	t_parse *p;
	char **new_argv;

	if (!lst_size)
		return (NULL);
	new_argv = (char **)malloc(sizeof(char *) * (lst_size + 1));
	if (!new_argv)
		ft_malloc_exit();
	p = parse_node;
	lst_size = 0;
	while (p)
	{
		if (p->type)
			p = ft_is_redirect_arg(p);
		else
		{
			new_argv[lst_size++] = ft_strdup(p->arg);
			p = p->next;
		}
	}
	new_argv[lst_size] = NULL;
	return (new_argv);
}
