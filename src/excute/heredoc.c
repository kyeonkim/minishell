/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.kr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/04/01 15:36:36 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/04/04 02:27:52 by kyeonkim         ###   ########seoul.kr  */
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

char	*ft_handling_env(char *buf, t_env *custom_env)
{
	int		count;
	int		total_size;
	char	*new_buf;
	
	if (!buf)
		return (NULL);
	count = ft_env_dollar_count(buf);
	while (count--)
	{
		total_size = ft_total_size(buf, custom_env);
		new_buf = (char *)malloc(sizeof(char) * (total_size + 1));
		if (!new_buf)
			ft_malloc_exit();
		buf = ft_env_converter(buf, new_buf, NULL, custom_env);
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
	if (buf)
	{
		if (!rd->is_quote)
			buf = ft_handling_env(buf, envp);
		ft_putstr_fd(buf, filedes[1]);
	}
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
