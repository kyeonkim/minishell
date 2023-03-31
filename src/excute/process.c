/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.kr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/31 16:56:52 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/03/31 17:04:25 by kyeonkim         ###   ########seoul.kr  */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_main_process(t_data **p_data, int *filedes, int size, t_exec_vars *e_vars)
{
	signal(SIGINT, sig_handler_excute);
	if ((*p_data)->is_heredoc)
	{
		ft_wait();
		if (g_exit_state == 130)
			e_vars->t_size = 0;
		else
			e_vars->t_size--;
	}
	if (e_vars->prev_fd != -1)
		close(e_vars->prev_fd);
	if (size)
	{
		close(filedes[1]);
		e_vars->prev_fd = filedes[0];
		*p_data = (*p_data)->next;
	}
	return (e_vars->t_size);
}

void	ft_sub_process_end(t_data *parsing_data, int prev_pipe_fd, t_env *envp)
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
		ft_excute_built_in(parsing_data, envp);
		exit(EXIT_FAILURE);
	}
	else
		ft_execve(parsing_data->path, parsing_data, envp);
}

void	ft_sub_process(t_data *parsing_data, int *filedes, int prev_pipe_fd, t_env *envp)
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
		ft_excute_built_in(parsing_data, envp);
		exit(EXIT_FAILURE);
	}
	else
		ft_execve(parsing_data->path, parsing_data, envp);
}