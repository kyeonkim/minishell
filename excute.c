#include "include/minishell.h"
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
    int fd;

    if (prev_pipe_fd != -1)
    {
        dup2(prev_pipe_fd, STDIN_FILENO);
        close(prev_pipe_fd);
    }
    while (parsing_data->rd)
    {
        if (parsing_data->rd->type == IN)
        {   
            fd = open(parsing_data->rd->argument, O_RDONLY, 0644);
            dup2(fd, STDIN_FILENO);
            close(fd);
        }
        else if (parsing_data->rd->type == OUT)
        {
            fd = open(parsing_data->rd->argument, O_WRONLY | O_TRUNC | O_CREAT, 0644);
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }
        else if (parsing_data->rd->type == HEREDOC)
        {
            char    *line;
            char    *buf;
            char    *temp;
            int     filedes[2];
            char    *limit;

            buf = NULL;
            if (!parsing_data->rd->argument)
                exit(1);
            limit = ft_strjoin(parsing_data->rd->argument, "\n");
            free(parsing_data->rd->argument);
            while(1)
            {
                write(STDOUT_FILENO, "here_doc> ", ft_strlen("here_doc> "));
                line = get_next_line(STDIN_FILENO);
                if (!line || !ft_strcmp(line, (char *)limit))
                    break;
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
            free(line);
            pipe(filedes);
            write(filedes[1], buf, ft_strlen(buf));
            dup2(filedes[0], STDIN_FILENO);
            close(filedes[0]);
            close(filedes[1]);
        }
        else if (parsing_data->rd->type == APPEND)
        {
            fd = open(parsing_data->rd->argument, O_WRONLY | O_APPEND | O_CREAT, 0644);
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }
        parsing_data->rd = parsing_data->rd->next;
    }
    ft_execve(parsing_data->path, parsing_data);
}

void ft_cmd(t_data *parsing_data, int *filedes, int prev_pipe_fd)
{
    int fd;

    if (prev_pipe_fd != -1)
    {
        dup2(prev_pipe_fd, STDIN_FILENO);
        close(prev_pipe_fd);
    }
    dup2(filedes[1], STDOUT_FILENO);

    while (parsing_data->rd)
    {
        if (parsing_data->rd->type == IN)
        {
            fd = open(parsing_data->rd->argument, O_RDONLY, 0644);
            dup2(fd, STDIN_FILENO);
            close(fd);
        }
        else if (parsing_data->rd->type == OUT)
        {
            fd = open(parsing_data->rd->argument, O_WRONLY | O_TRUNC | O_CREAT, 0644);
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }
        else if (parsing_data->rd->type == APPEND)
        {
            fd = open(parsing_data->rd->argument, O_WRONLY | O_APPEND | O_CREAT, 0644);
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }
        parsing_data->rd = parsing_data->rd->next;
    }
    close(filedes[0]);
    close(filedes[1]);
    ft_execve(parsing_data->path, parsing_data);
}

// HERE_DOC(3)
/*
    반복적으로 돌며 readline 으로 한줄씩 받아와 길이를 세서
    해당 길이로 메모리 공간(malloc)을 만들고 추가한다.
    이전에 값이 있을 경우, 해당 값과 같이 추가한다.
    HERE_DOC 이후,
    잘 모르겠음. 테스트 더 필요.
    <<lmt grep a1 <infile 이럴 경우,
    HERE_DOC으로 받은 a1 들을 디스플레이에 출력하며 <infile은 무시됨.
    <<lmt grep a1 >infile 이럴 경우,
    명령어를 수행하고 infile에 출력함.
*/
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
