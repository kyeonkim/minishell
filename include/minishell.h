#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <stdlib.h>
# include <unistd.h>
# include <errno.h>
# include <sys/wait.h>
# include <signal.h>
# include <fcntl.h>
# include <termios.h>
# include "../libft/libft.h"
# include "get_next_line.h"

# define SINGLE 0
# define DOUBLE 1
# define NONE 2 

# define IN 1
# define OUT 2
# define APPEND 3
# define HEREDOC 4

# define NON_VALID 0
# define VALID 1

# define SUCCESS 0
# define ERROR 1

# define NONE_ERR 0
# define NUMERIC_REQUIRED 1
# define TOO_MANY_ARGUMENTS 2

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

enum e_parse_type
{
    CMD = 0,
    t_IN = 1,
    t_OUT = 2,
    t_APPEND = 3,
    t_HEREDOC = 4
};

typedef struct s_parse
{
    char            *arg;
    int             type;
    struct s_parse  *next;
}   t_parse;

// parse 
void	t_data_lstadd_back(t_data **lst, t_data *new);
void    t_rd_lstadd_back(t_rd **lst, t_rd *new);
t_data  *ft_parsing_process(char *line);
char    *ft_make_path(t_data *parsing_data);
t_data	*ft_path(t_data *parsing_data);
char    *ft_get_line();
int not_charset(char c, char charset);
void ft_double_free(char **argv);
void	t_data_lstclear(t_data **lst);
void	t_data_lst_delone(t_data *lst);

// execute
void    ft_excute(t_data *parsing_data, int size);
int     ft_check_built_in(t_data *cmd);
void    ft_excute_built_in(t_data *parsing_data);
int     t_data_lstsize(t_data *lst);

// *builtin*
void    ft_export();
size_t count_size(char *str, int *flag);
size_t count_total_size(char *str);
char *trim_env(char const *s, unsigned int start, size_t len);

void	ft_exit(t_data *parsing_data);
void	ft_malloc_exit();

void	ft_pwd();

void	ft_unset(t_data *parsing_data);

t_env	*env_lstnew(char *content);
void    ft_free_env(t_env *env);
void	env_lstadd_back(t_env **lst, t_env *new);
void	ft_env();
void	ft_echo(t_data *parsing_data);
void    ft_cd(t_data* parsing_data);

// upd_piscine_split
char	**upd_piscine_split(char *str, char *charset);
char	*upd_strjoin(int size, char **strs);
// char	*upd_strjoin(int size, char **strs, char *sep);

// upd_split
char **upd_split(char const *s, char c);
void quote_flag(char quote, int *flag);

// signal
void    sig_handler(int signum);
void	sig_handler_quit(int signum);
// void    init_rl_catch_signals(void);

// error
void	ft_defined_error(char *error_message, char *arg);
void	ft_standard_error(char *argv);

// test_print
void    test_print_cmd(t_data *parsing_data);
void    test_print_redirection(t_data *parsing_data);
void    test_print_loop_str(char **str);
void    test_print_t_temp_node(t_temp_node *head);
void    test_print_parse_node(t_parse *parse_node);

#endif