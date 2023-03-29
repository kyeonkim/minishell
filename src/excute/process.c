#include "minishell.h"

int	ft_main_process(t_data **p_data, int *filedes, int *prev_fd, int size, int t_size)
{
	int status;

	signal(SIGINT, sig_handler_excute);
	if ((*p_data)->is_heredoc)
	{
		waitpid(0, &status, 0);
		if (WIFEXITED(status))
		{
			t_size--;
			g_exit_state = WEXITSTATUS(status);
		}
		else
		{
			if (status == 2)
			{
				t_size = 0;
				g_exit_state = 130;
			}
			else
			{
				t_size--;
				g_exit_state = status;
			}
		}
	}
	if (*prev_fd != -1)
		close(*prev_fd);
	if (size)
	{
		close(filedes[1]);
		*prev_fd = filedes[0];
		*p_data = (*p_data)->next;
	}
	return (t_size);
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