#include "minishell.h"

void ft_excute(char *path, t_data *parsing_data)
{
    pid_t   pid;

    pid = fork();
    if (pid == 0)
    {
        if(execve(path, parsing_data->argv, NULL) == -1)
        {
            perror(NULL);
            exit(errno);
        }
    }
    else
        wait(NULL);
}