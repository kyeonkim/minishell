/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   excute.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.kr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/27 22:16:51 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/03/28 16:20:44 by kyeonkim         ###   ########seoul.kr  */
/*                                                                            */
/* ************************************************************************** */

#include "include/minishell.h"

int	t_env_lstsize(t_env *lst)
{
	int	count;

	count = 0;
	while (lst)
	{
		count++;
		lst = lst->next;
	}
	return (count);
}

char	**ft_list_to_arr(t_env *envp)
{
	char	**temp_arr;
	int		i;

	temp_arr = (char **)malloc(sizeof(char *) * (t_env_lstsize(envp) + 1));
	if (!temp_arr)
		return (NULL);
	i = 0;
	while (envp)
	{
		temp_arr[i] = ft_strdup(envp->content);
		envp = envp->next;
		i++;
	}
	temp_arr[i] = NULL;
	return (temp_arr);
}

void	ft_execve(char *path, t_data *parsing_data)
{
	char	**envp;

	envp = ft_list_to_arr(g_global.custom_env);
	if (!parsing_data->argv)
		exit(0);
	if (access(path, F_OK) == -1)
	{
		ft_putstr_fd(parsing_data->argv[0], 2);
		ft_putstr_fd(": command not found\n", 2);
		exit(errno);
	}
	if (access(path, X_OK) == -1)
	{
		perror(parsing_data->argv[0]);
		exit(errno);
	}
	if (execve(path, parsing_data->argv, envp) == -1)
	{
		perror(NULL);
		exit(errno);
	}
}

char	*ft_heredoc_get_line(char *limit, int std_in_fd, int std_out_fd)
{
	char	*line;
	char	*buf;
	char	*temp;

	line = NULL;
	buf = NULL;
	while (1)
	{
		ft_putstr_fd("here_doc> ", std_out_fd);
		line = get_next_line(std_in_fd);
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

void	ft_heredoc(t_rd *rd, int std_in_fd, int std_out_fd)
{
	char	*buf;
	int		filedes[2];
	char	*limit;

	buf = NULL;
	limit = ft_strjoin(rd->argument, "\n");
	free(rd->argument);
	buf = ft_heredoc_get_line(limit, std_in_fd, std_out_fd);
	pipe(filedes);
	ft_putstr_fd(buf, filedes[1]);
	dup2(filedes[0], STDIN_FILENO);
	if (buf)
	{
		free(buf);
		buf = NULL;
	}
	close(filedes[0]);
	close(filedes[1]);
}

// error 처리 필요 --- kyeonkim
void	ft_other_redirection(char *argument, int std_fd, int option)
{
	int	fd;

	fd = open(argument, option, 0644);
	if (fd == -1)
	{
		perror(argument);
		exit(errno);
	}
	dup2(fd, std_fd);
	close(fd);
}

void	ft_redirection(t_data *parsing_data, int std_in_fd, int std_out_fd)
{
	t_rd	*rd;

	rd = parsing_data->rd;
	while (rd)
	{
		if (rd->type == IN)
			ft_other_redirection(rd->argument, STDIN_FILENO, O_RDONLY);
		else if (rd->type == OUT)
			ft_other_redirection(rd->argument, STDOUT_FILENO, \
				O_WRONLY | O_TRUNC | O_CREAT);
		else if (rd->type == HEREDOC)
			ft_heredoc(rd, std_in_fd, std_out_fd);
		else if (rd->type == APPEND)
			ft_other_redirection(rd->argument, STDOUT_FILENO, \
				O_WRONLY | O_APPEND | O_CREAT);
		rd = rd->next;
	}
}

void	ft_sub_process_end(t_data *parsing_data, int prev_pipe_fd)
{
	int	std_in_fd;
	int	std_out_fd;

	std_in_fd = dup(STDIN_FILENO);
	std_out_fd = dup(STDOUT_FILENO);
	if (prev_pipe_fd != -1)
	{
		dup2(prev_pipe_fd, STDIN_FILENO);
		close(prev_pipe_fd);
	}
	ft_redirection(parsing_data, std_in_fd, std_out_fd);
	if (ft_check_built_in(parsing_data))
	{
		ft_excute_built_in(parsing_data);
		exit(EXIT_FAILURE);
	}
	else
		ft_execve(parsing_data->path, parsing_data);
}

void	ft_sub_process(t_data *parsing_data, int *filedes, int prev_pipe_fd)
{
	int	std_in_fd;
	int	std_out_fd;

	std_in_fd = dup(STDIN_FILENO);
	std_out_fd = dup(STDOUT_FILENO);
	if (prev_pipe_fd != -1)
	{
		dup2(prev_pipe_fd, STDIN_FILENO);
		close(prev_pipe_fd);
	}
	dup2(filedes[1], STDOUT_FILENO);
	ft_redirection(parsing_data, std_in_fd, std_out_fd);
	close(filedes[0]);
	close(filedes[1]);
	if (ft_check_built_in(parsing_data))
	{
		ft_excute_built_in(parsing_data);
		exit(EXIT_FAILURE);
	}
	else
		ft_execve(parsing_data->path, parsing_data);
}

void	ft_tolower_env(char *str)
{
	while (*str)
	{
		if (*str >= 'A' && *str <= 'Z')
			*str += 32;
		str++;
	}
}

// 대소문자 구분 X : ft_echo, ft_pwd, ft_env
int	ft_check_built_in(t_data *parsing_data)
{
	char	*str;
	int		is_built_in;

	if (!parsing_data->argv)
		return (0);
	str = ft_strdup(parsing_data->argv[0]);
	ft_tolower_env(str);
	is_built_in = 0;
	if (!ft_strcmp(parsing_data->argv[0], "export"))
		is_built_in = 1;
	else if (!ft_strcmp(str, "env"))
		is_built_in = 1;
	else if (!ft_strcmp(str, "echo"))
		is_built_in = 1;
	else if (!ft_strcmp(parsing_data->argv[0], "cd"))
		is_built_in = 1;
	else if (!ft_strcmp(parsing_data->argv[0], "exit"))
		is_built_in = 1;
	else if (!ft_strcmp(str, "pwd"))
		is_built_in = 1;
	else if (!ft_strcmp(parsing_data->argv[0], "unset"))
		is_built_in = 1;
	free(str);
	return (is_built_in);
}

// 대소문자 구분 X : ft_echo, ft_pwd, ft_env
void	ft_excute_built_in(t_data *parsing_data)
{
	char	*str;

	if (!parsing_data->argv)
		return ;
	str = ft_strdup(parsing_data->argv[0]);
	ft_tolower_env(str);
	if (!ft_strcmp(parsing_data->argv[0], "export"))
		ft_export(parsing_data);
	else if (!ft_strcmp(str, "env"))
		ft_env();
	else if (!ft_strcmp(str, "echo"))
		ft_echo(parsing_data);
	else if (!ft_strcmp(parsing_data->argv[0], "cd"))
		ft_cd(parsing_data);
	else if (!ft_strcmp(parsing_data->argv[0], "exit"))
		ft_exit(parsing_data);
	else if (!ft_strcmp(str, "pwd"))
		ft_pwd();
	else if (!ft_strcmp(parsing_data->argv[0], "unset"))
		ft_unset(parsing_data);
	free(str);
}

void	ft_main_process(t_data **p_data, int *filedes, int *prev_fd, int size)
{
	if (*prev_fd != -1)
		close(*prev_fd);
	if (size)
	{
		close(filedes[1]);
		*prev_fd = filedes[0];
		*p_data = (*p_data)->next;
	}
}

void	ft_pipe(int *filedes)
{
	if (pipe(filedes) == -1)
	{
		perror(NULL);
		exit(errno);
	}
}

void	ft_excute(t_data *parsing_data, int size)
{
	pid_t	pid;
	int		filedes[2];
	int		prev_pipe_fd;

	prev_pipe_fd = -1;
	while (size--)
	{
		if (size)
			ft_pipe(filedes);
		pid = fork();
		signal(SIGQUIT, sig_handler_quit);
		if (!pid && !size)
			ft_sub_process_end(parsing_data, prev_pipe_fd);
		else if (!pid)
			ft_sub_process(parsing_data, filedes, prev_pipe_fd);
		else
			ft_main_process(&parsing_data, filedes, &prev_pipe_fd, size);
	}
}
