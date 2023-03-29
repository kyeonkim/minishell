/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.kr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/29 15:22:21 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/03/29 19:42:11 by kyeonkim         ###   ########seoul.kr  */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int		ft_env_dollar_count(char *str)
{
	int		i;
	int		count;

	i = 0;
	count = 0;
	while (str[i])
	{
		if (str[i] == '$')
			count++;
		i++;
	}
	return (count);
}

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

void ft_double_free(char **argv)
{
	int i;

	i = 0;
	while (argv[i])
	{
		if (argv[i])
			free(argv[i]);
		i++;
	}
	free(argv);
}

int ft_validate_arg(char *arg)
{
	if (ft_strchr(arg, '<') || ft_strchr(arg, '>'))
		return (0);
	return (1);
}

char *ft_make_err_arg(char *arg)
{
	int type;
	int start;
	size_t len;
	int i;

	len = 2;
	i = 0;
	if (arg[i] == '<')
		type = IN;
	else if (arg[i] == '>')
		type = OUT;
	else
		return ("newline");
	i++;
	if ((arg[i] == '<' && type == IN) || (arg[i] == '>' && type == OUT))
		start = 2;
	else
		start = 1;
	if (type == IN)
		len = 3;
	return (ft_substr(arg, start, len));
}