/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   make_path.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.kr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/29 15:21:37 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/03/29 19:43:29 by kyeonkim         ###   ########seoul.kr  */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_data	*ft_path(t_data *parsing_data)
{
	char	*get_env_path;
	char	**env_path;
	t_data	*p;

	get_env_path = getenv("PATH");
	env_path = upd_split(get_env_path, ':');
	if (!env_path)
	{
		t_data_lstclear(&parsing_data);
		return (NULL);
	}
	p = parsing_data;
	while (p)
	{
		if (p->argv)
			p->path = ft_find_path(env_path, p->argv[0]);
		p = p->next;
	}
	ft_double_free(env_path);
	return (parsing_data);
}

char	*ft_find_path(char **env_path, char *cmd)
{
	char	*path;
	char	*temp;
	int		i;

	i = 0;
	path = NULL;
	while (env_path[i])
	{
		temp = ft_strjoin(env_path[i], "/");
		path = ft_strjoin(temp, cmd);
		free(temp);
		temp = NULL;
		if (!access(path, F_OK))
			return (path);
		free(path);
		path = NULL;
		i++;
	}
	return (path);
}