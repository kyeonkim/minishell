#include "minishell.h"
#include <fcntl.h>

int prev_pipe_fd = -1;

void ft_execve(char *path, t_data *parsing_data)
{
    if (execve(path, parsing_data->argv, NULL) == -1)
    {
        perror(NULL);
        exit(errno);
    }
}
void    ft_cmd2(char *path, t_data *parsing_data, int filedes[2])
{
    (void)filedes;
    if (prev_pipe_fd != -1)
    {
        dup2(prev_pipe_fd, STDIN_FILENO);
        close(prev_pipe_fd);
    }
    ft_execve(path, parsing_data);
}

void    ft_cmd(char *path, t_data *parsing_data, int filedes[2])
{
    if (prev_pipe_fd != -1)
    {
    	dup2(prev_pipe_fd, STDIN_FILENO);
        close(prev_pipe_fd);
    }
	dup2(filedes[1], STDOUT_FILENO);
    close(filedes[0]);
	close(filedes[1]);
    ft_execve(path, parsing_data);
}

void ft_excute(char *path, t_data *parsing_data, int size)
{
    pid_t   pid;
    int     filedes[2];

    while (size--)
    {
        if (size)
            pipe(filedes);
        pid = fork();
        if (!pid && !size)
            ft_cmd2(path, parsing_data, filedes);
        else if (!pid)
            ft_cmd(path, parsing_data, filedes);
        else
        {
            waitpid(pid, NULL, WNOHANG);
       	    close(filedes[1]);
			if (prev_pipe_fd != -1)
				close(prev_pipe_fd);
		    prev_pipe_fd = filedes[0];
            parsing_data = parsing_data->next;
        }
    }
}
