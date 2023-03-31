#include "minishell.h"

char	*ft_heredoc_get_line(char *limit)
{
	char	*line;
	char	*buf;
	char	*temp;

	line = NULL;
	buf = NULL;
	while (1)
	{
		ft_putstr_fd("here_doc> ", STDOUT_FILENO);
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

void ft_fork_heredoc(t_rd *rd, int *filedes)
{
	char *limit;
	char *buf;

	buf = NULL;
	limit = ft_strjoin(rd->argument, "\n");
	signal(SIGINT, SIG_DFL);
	buf = ft_heredoc_get_line(limit);
	ft_putstr_fd(buf, filedes[1]);
	close(filedes[0]);
	close(filedes[1]);
	if (buf)
	{
		free(buf);
		buf = NULL;
	}
	free(limit);
	exit(EXIT_SUCCESS);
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
			write(STDOUT_FILENO, "\n", 1);
			g_exit_state = 130;
			return (1);
		}
		else
			g_exit_state = status;
	}
	return (0);
}

int	ft_heredoc_parents(t_rd *rd, int *filedes)
{
	pid_t pid;

	while (rd)
	{
		if (rd->type == HEREDOC)
		{
			pipe(filedes);
			pid = fork();
			if (!pid)
				ft_fork_heredoc(rd, filedes);
			else
			{
				if (ft_waitpid_heredoc(pid))
					return (1);
				close(filedes[1]);
			}
		}
		rd = rd->next;
	}
	return (0);
}

void ft_heredoc_child(int *filedes)
{
	dup2(filedes[0], STDIN_FILENO);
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
		ft_putstr_fd("minishell: ", 2);
		perror(argument);
		exit(EXIT_FAILURE);
	}
	dup2(fd, std_fd);
	close(fd);
}

void	ft_redirection(t_data *parsing_data, int *filedes)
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
			ft_heredoc_child(filedes);
		else if (rd->type == APPEND)
			ft_other_redirection(rd->argument, STDOUT_FILENO, \
								 O_WRONLY | O_APPEND | O_CREAT);
		rd = rd->next;
	}
}