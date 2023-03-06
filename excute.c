#include "minishell.h"

// ./pipex infile "ls -l" "wc -l" outfile
// cat -e | echo "Abc" | ls -l

// cat /dev/urandom | head -1 |

/*
# define NONE 0
# define IN 1
# define OUT 2
# define HEREDOC 3
# define APPEND 4
*/
/*
int check_redirections(char *is_reddirect)
{
    if (!ft_strcmp(is_reddirect, "<"))
        return (IN);
    else if (!ft_strcmp(is_reddirect, ">"))
        return (OUT);
    else if (!ft_strcmp(is_reddirect, "<<"))
        return (HEREDOC);
    else if (!ft_strcmp(is_reddirect, ">>"))
        return (APPEND);
}

int prev_pipe_fd = -1;
int filedes[2];

void    ft_cmd(char *path, t_data *parsing_data)
{
    int i = 0;
    while (parsing_data->argv[i])
    {
        if (check_redirections(parsing_data->argv[i]))
        {
            if (!parsing_data->argv[++i])

        }
        i++;
    }
    if (prev_pipe_fd != -1)
    {
    	dup2(prev_pipe_fd, STDIN_FILENO);
        close(prev_pipe_fd);
    }
	else
    {
        dup2(filedes[0], STDIN_FILENO);
        close(filedes[0]);
    }
	dup2(filedes[1], STDOUT_FILENO);
	close(filedes[1]);
    if (execve(path, parsing_data->argv, NULL) == -1)
	{
		perror(NULL);
		exit(errno);
	}
}

void pipex(char *path, t_data *parsing_data, int size)
{
    pid_t   pid;

    while (size--)
    {
        if (!size)
            pipe(filedes);
        pid = fork();
        if (!pid && !size) 
            ft_cmd2(path, parsing_data);
        else if (!pid)
            ft_cmd(path, parsing_data);
        else
        	close(filedes[1]);
			if (prev_pipe_fd != -1)
				close(prev_pipe_fd);
			prev_pipe_fd = filedes[0];
    }
}
*/
void ft_excute(char *path, t_data *parsing_data, int size)
{
    (void)size;
    execve(path, parsing_data->argv, NULL);
}
