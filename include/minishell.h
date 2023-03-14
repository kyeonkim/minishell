#ifndef MINISHELL_H
# define MINISHELL_H

# include <readline/readline.h>
# include <readline/history.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <errno.h>
# include "libft.h"
# include "get_next_line.h"

# define SINGLE 0
# define DOUBLE 1

# define IN 1
# define OUT 2
# define HEREDOC 3
# define APPEND 4

# define NON_VALID 0
# define VALID 1

# define SUCCESS 0
# define ERROR 1

typedef struct s_rd
{
    int type;
    char    *argument;
    struct s_rd *next;
} t_rd;

typedef struct s_data
{
    char            *path;
    char            **argv;
    struct s_data   *next;
    t_rd            *rd;
} t_data;

t_data  *add_node();
void	lstadd_back(t_data **lst, t_data *new);
void    t_rd_lstadd_back(t_rd **lst, t_rd *new);
t_data  *ft_parsing_data(char *line);
void    ft_make_path(t_data *parsing_data);
char    *get_line();

int not_charset(char c, char charset);
void    ft_excute(t_data *parsing_data, int size);
void    export();
void    env();
void double_free(char **argv);

// test_print
void    test_cmd_print(t_data *parsing_data);
void test_redirection_print(t_data *parsing_data);

#endif