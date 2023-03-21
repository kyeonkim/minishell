#ifndef MINISHELL_H
# define MINISHELL_H

# include <readline/readline.h>
# include <readline/history.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <errno.h>
# include <sys/wait.h>
# include "libft.h"
# include "get_next_line.h"

# define SINGLE 0
# define DOUBLE 1
# define NONE 2 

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
    int		type;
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

typedef struct s_env
{
    char            *content;
    char            *key;
    char            *value;
    struct s_env    *next;
}   t_env;

typedef struct s_global
{
    t_env   *custom_env;
    int     status;
} t_global;

t_global g_global;

typedef struct s_temp_node
{
    char                *str;
    int                 is_quote;
    struct  s_temp_node *next;
}   t_temp_node;

// parse 
t_data  *ft_add_node();
void	lstadd_back(t_data **lst, t_data *new);
void    t_rd_lstadd_back(t_rd **lst, t_rd *new);
t_data  *ft_parsing_process(char *line);
void    ft_make_path(t_data *parsing_data);
char    *get_line();
int not_charset(char c, char charset);
size_t double_ptr_size(char **str);
void double_free(char **argv);

// execute
void    ft_excute(t_data *parsing_data, int size);

// *builtin*
void    export();
size_t count_size(char *str, int *flag);
size_t count_total_size(char *str);
char *trim_env(char const *s, unsigned int start, size_t len);

void	ft_exit(t_data *parsing_data);

void	pwd();

void	unset(t_data *parsing_data);

t_env	*env_lstnew(char *content);
void	env_lstadd_back(t_env **lst, t_env *new);
void	env();
void	echo(t_data *parsing_data);
void    cd(t_data* parsing_data);

// piscine_split
char	**piscine_split(char *str, char *charset);
char	*p_ft_strjoin(int size, char **strs);
// char	*p_ft_strjoin(int size, char **strs, char *sep);

// ft_split
void quote_flag(char quote, int *flag);

// test_print
void    test_print_cmd(t_data *parsing_data);
void    test_print_redirection(t_data *parsing_data);
void    test_print_loop_str(char **str);

#endif