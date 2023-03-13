#include "minishell.h"
#include <fcntl.h>

void ft_execve(char *path, t_data *parsing_data)
{
    extern char **environ;

    if (execve(path, parsing_data->argv, environ) == -1)
    {
        perror(NULL);
        exit(errno);
    }
}

void ft_cmd2(t_data *parsing_data, int prev_pipe_fd)
{
    if (prev_pipe_fd != -1)
    {
        dup2(prev_pipe_fd, STDIN_FILENO);
        close(prev_pipe_fd);
    }
    ft_execve(parsing_data->path, parsing_data);
}

void ft_cmd(t_data *parsing_data, int *filedes, int prev_pipe_fd)
{
    if (prev_pipe_fd != -1)
    {
        dup2(prev_pipe_fd, STDIN_FILENO);
        close(prev_pipe_fd);
    }
    dup2(filedes[1], STDOUT_FILENO);
    close(filedes[0]);
    close(filedes[1]);
    ft_execve(parsing_data->path, parsing_data);
}

void ft_excute(t_data *parsing_data, int size)
{
    pid_t pid;
    int filedes[2];
    int prev_pipe_fd;

    prev_pipe_fd = -1;
    while (size--)
    {
        if (size)
            pipe(filedes);
        pid = fork();
        if (!pid && !size)
            ft_cmd2(parsing_data, prev_pipe_fd);
        else if (!pid)
            ft_cmd(parsing_data, filedes, prev_pipe_fd);
        else
        {
            if (prev_pipe_fd != -1)
                close(prev_pipe_fd);
            if (size)
            {
                close(filedes[1]);
                prev_pipe_fd = filedes[0];
                parsing_data = parsing_data->next;
            }
        }
    }
}
