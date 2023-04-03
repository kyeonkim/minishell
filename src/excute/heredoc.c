/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/04/01 15:36:36 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/04/03 22:16:23 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_heredoc_child(int *filedes)
{
	dup2(filedes[0], STDIN_FILENO);
	close(filedes[0]);
	close(filedes[1]);
}

void	close_fd_heredoc(t_exec_vars *e_vars, int *filedes, int size)
{
	if (size)
	{
		close(filedes[0]);
		close(filedes[1]);
	}
	close(e_vars->filedes_here[0]);
}

int	ft_waitpid_heredoc(pid_t pid)
{
	int	status;

	waitpid(pid, &status, 0);
	if (WIFEXITED(status))
		g_exit_state = WEXITSTATUS(status);
	else
	{
		if (status == 2)
		{
			g_exit_state = 1;
			return (1);
		}
		else
			g_exit_state = status;
	}
	return (0);
}

char	*ft_search_env(char *key, t_env *custom_env)
{
	t_env	*temp;

	temp = custom_env;
	while (temp)
	{
		if (!ft_strcmp(key, temp->key))
			return (temp->content);
		temp = temp->next;
	}
	return (NULL);
}

int	ft_check_env_dollar_here(char *ft_env)
{
	int		i;

	i = 0;
	while (ft_env[i])
	{
		if (ft_env[i] == '$')
		{
			if (!ft_env[i + 1])
				return (1);
		}
		i++;
	}
	return (0);
}

char	*ft_env_convert_here(char *ft_env, t_env *envp)
{
	t_env	*head;

	if (ft_check_env_dollar_here(ft_env))
		return (ft_env);
	head = envp;
	while (head)
	{
		if (!ft_strcmp("$?", ft_env))
		{
			free(ft_env);
			ft_env = ft_itoa(g_exit_state);
			return (ft_env);
		}
		if (!ft_strcmp(head->key, ft_env + 1))
		{
			free(ft_env);
			ft_env = ft_strdup(head->value);
			return (ft_env);
		}
		head = head->next;
	}
	free(ft_env);
	ft_env = ft_strdup("\0");
	return (ft_env);
}

char	*here_env_converter(char *str, char *af_s, char *ft_env, t_env *envp)
{
	int	size;
	int	end;
	int	i;

	size = -1;
	while (str[++size] != '$')
		af_s[size] = str[size];
	end = 1;
	while (str[size + end] && ft_check_env(str[size + end]))
		end++;
	if (str[size + end] == '?' && end == 1)
		end++;
	ft_env = ft_substr(str, size, end);
	ft_env = ft_env_convert_here(ft_env, envp);
	i = -1;
	while (ft_env[++i])
		af_s[size + i] = ft_env[i];
	size -= 1;
	while (str[++size + end])
		af_s[size + i] = str[size + end];
	af_s[size + i] = 0;
	free(str);
	str = NULL;
	free(ft_env);
	return (af_s);
}

int	here_total_size(char *str, t_env *envp)
{
	int		size;
	int		end;
	char	*ft_env;

	size = 0;
	end = 0;
	ft_env = NULL;
	while (str[size] != '$')
		size++;
	end = 1;
	while (str[size + end] && ft_check_env(str[size + end]))
		end++;
	if (str[size + end] == '?' && end == 1)
		end++;
	ft_env = ft_substr(str, size, end);
	size += end;
	while (str[size])
		size++;
	ft_env = ft_env_convert_here(ft_env, envp);
	size += ft_strlen(ft_env) - end;
	free(ft_env);
	return (size);
}

char	*ft_handling_env(char *buf, t_env *custom_env)
{
	int		count;
	int		total_size;
	char	*new_buf;
	
	count = ft_env_dollar_count(buf);
	while (count--)
	{
		total_size = here_total_size(buf, custom_env);
		new_buf = (char *)malloc(sizeof(char) * (total_size + 1));
		if (!new_buf)
			ft_malloc_exit();
		buf = here_env_converter(buf, new_buf, NULL, custom_env);
	}
	return (buf);
}

void	ft_fork_heredoc(t_rd *rd, int *filedes, t_env *envp)
{
	char	*limit;
	char	*buf;

	limit = ft_strjoin(rd->argument, "\n");
	signal(SIGINT, SIG_DFL);
	buf = ft_heredoc_get_line(limit);
	buf = ft_handling_env(buf, envp);
	if (buf)
		ft_putstr_fd(buf, filedes[1]);
	close(filedes[0]);
	close(filedes[1]);
	free(buf);
	free(limit);
	exit(EXIT_SUCCESS);
}

char	*ft_heredoc_get_line(char *limit)
{
	char	*line;
	char	*buf;
	char	*temp;

	line = NULL;
	buf = NULL;
	while (1)
	{
		ft_putstr_fd("> ", STDOUT_FILENO);
		line = get_next_line(STDIN_FILENO);
		if (!line || !ft_strcmp(line, (char *)limit))
			break ;
		if (!buf)
			buf = ft_strdup(line);
		else
		{
			temp = buf;
			buf = ft_strjoin(buf, line);
			free(temp);
		}
		free(line);
	}
	if (line)
		free(line);
	return (buf);
}
