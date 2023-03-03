#ifndef MINISHELL_H
# define MINISHELL_H

# include <readline/readline.h>
# include <readline/history.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <errno.h>
# include "libft.h"

# define SINGLE 0
# define DOUBLE 1

typedef struct s_data
{
    char **argv;
    struct s_data *next;
} t_data;

t_data  *add_node();
void	lstadd_back(t_data **lst, t_data *new);
t_data  *ft_parsing_data(char *line);
char    *ft_make_path(char *argv);
char    *get_line();
void    ft_excute(char *path, t_data *parsing_data);
void    export();
void    env();

#endif