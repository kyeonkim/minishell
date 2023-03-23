/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/23 17:54:30 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/03/23 18:11:37 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/minishell.h"

void    t_rd_lstadd_back(t_rd **lst, t_rd *new)
{
    t_rd *head;

    if (!(*lst))
        *lst = new;
    else
    {
        head = *lst;
        while (head->next)
            head = head->next;
        head->next = new;
    }
}

void t_data_lstadd_back(t_data **lst, t_data *new)
{
    t_data *head;

    if (!(*lst))
        *lst = new;
    else
    {
        head = *lst;
        while (head->next)
            head = head->next;
        head->next = new;
    }
}

void ft_double_free(char **argv)
{
    int i;

    i = 0;
    while (argv[i])
    {
        free(argv[i]);
        i++;
    }
    free(argv);
}

t_temp_node *ft_quote_add_node(char *str, int is_quote)
{
    t_temp_node *node;

    node = (t_temp_node *)malloc(sizeof(t_temp_node));
    if (!node)
        return (NULL);
    node->str = str;
    node->is_quote = is_quote;
    node->next = NULL;
    return (node);
}

void quote_lstadd_back(t_temp_node **lst, t_temp_node *new)
{
    t_temp_node *temp;

    temp = *lst;
    if (!(*lst) && new)
    {
        *lst = new;
        return;
    }
    else if (!new)
        return;
    while ((*lst)->next)
        *lst = (*lst)->next;
    (*lst)->next = new;
    *lst = temp;
}

int     ft_is_quote(char c)
{
    int is_quote;

    if (c == '\'')
        is_quote = SINGLE;
    else
        is_quote = DOUBLE;
    return (is_quote);
}

size_t count_size(char *str, int *flag)
{
    size_t size;

    size = 0;
    while (*str)
    {
        if ((flag[SINGLE] && *str == '\'') || (flag[DOUBLE] && *str == '\"'))
        {
            quote_flag(*str, flag);
            break;
        }
        if (!flag[SINGLE] && !flag[DOUBLE] && (*str == '\'' || *str == '\"'))
            break;
        str++;
        size++;
    }
    return (size);
}

char *trim_env(char const *s, unsigned int start, size_t len)
{
    char	*str;
    size_t	i;

    if (!s)
        return (NULL);
    if (!len || ft_strlen((char *)s) <= start)
        str = (char *)malloc(sizeof(char));
    else
        str = (char *)malloc(sizeof(char) * (ft_strlen((char *)s) - start + 1));
    if (!str)
        return (NULL);
    i = 0;
    while (i < len && s[start])
        str[i++] = s[start++];
    str[i] = '\0';
    return (str);
}

t_temp_node *ft_divied_quote(char *str, t_temp_node *head)
{
    int		        flag[2];
    size_t	        size;
    int             is_quote;

    ft_bzero((void *)flag, sizeof(int) * 2);
    while (*str)
    {
        if (!flag[SINGLE] && !flag[DOUBLE] && *str != '\'' && *str != '\"')
        {
            size = count_size(str, flag);
            quote_lstadd_back(&head, ft_quote_add_node(trim_env(str, 0, size), NONE));
            str += size;
        }
        if (*str == '\'' || *str == '\"')
        {
            quote_flag(*str, flag);
            is_quote = ft_is_quote(*str++);
            size = count_size(str, flag);
            quote_lstadd_back(&head, ft_quote_add_node(trim_env(str, 0, size), is_quote));
            str += size + 1;
        }
    }
    return (head);
}

char *ft_env_convert(char *ft_env)
{
    t_env   *head;
    char    *value;

    head = g_global.custom_env;
    while (head)
    {
        if (!ft_strcmp(head->key, ft_env))
        {
            value = ft_strdup(head->value);
            free(ft_env);
            return (value);
        }
        head = head->next;
    }
    value = (char *)malloc(sizeof(char) * 1);
    value[0] = '\0';
    free(ft_env);
    return (value);
}

int ft_check_env(char c)
{
    if (ft_isalnum(c) || c == '_')
        return (1);
    else
        return (0);
}

int ft_total_size(char *str)
{
    int size = 0;
    int end = 0;
    char *ft_env;

    ft_env = NULL;
    while (str[size] != '$')
        size++;
    end = 1;
    while (str[size + end] && ft_check_env(str[size + end]))
        end++;
    ft_env = ft_substr(str, size + 1, end - 1);
    size += end;
    while (str[size])
        size++;
    ft_env = ft_env_convert(ft_env);
    size += ft_strlen(ft_env) - end;
    free(ft_env);
    return (size);
}

// Refactoring --- kyeonkim
char *ft_env_convert_process(char *bf_s, char *af_s)
{
    int size = 0;
    int end = 0;
    int i = 0;
    char *ft_env;

    ft_env = NULL;
    while (bf_s[size] != '$')
    {
        af_s[size] = bf_s[size];
        size++;
    }
    end = 1;
    while (bf_s[size + end] && ft_check_env(bf_s[size + end]))
        end++;
    ft_env = ft_substr(bf_s, size + 1, end - 1);
    ft_env = ft_env_convert(ft_env);
    i = 0;
    while (ft_env[i])
    {
        af_s[size + i] = ft_env[i];
        i++;
    }
    while (bf_s[size + end])
    {
        af_s[size + i] = bf_s[size + end];
        size++;
    }
    free(bf_s);
    free(ft_env);
    return (af_s);
}

char    *ft_create_new_argv(t_temp_node *head)
{
    char        *new_argv;
    t_temp_node *p;
    char        *temp;

    p = head;
    new_argv = NULL;
    while (p)
    {
        if (!new_argv)
            new_argv = ft_strdup(p->str);
        else
        {
            temp = new_argv;
            new_argv = ft_strjoin(new_argv, p->str);
            free(temp);
        }
        p = p ->next;
    }
    return (new_argv);
}

void	t_temp_node_lstdelone(t_temp_node *lst)
{
    if (!lst)
        return ;
    if (lst)
    {
        if (lst->str)
        {
            free(lst->str);
            lst->str = NULL;
        }
        lst->next = NULL;
        free(lst);
        lst = NULL;
    }
}

void    t_temp_node_lst_clear(t_temp_node **lst)
{
    t_temp_node	*temp;

    if (!(*lst))
        return ;
    while (*lst)
    {
        temp = (*lst)->next;
        t_temp_node_lstdelone(*lst);
        *lst = temp;
    }
    *lst = NULL;
}

t_data *ft_new_parsing_node()
{
    t_data *new_parsing_node;

    new_parsing_node = (t_data *)malloc(sizeof(t_data));
    if (!new_parsing_node)
        return (NULL);
    ft_bzero(new_parsing_node, sizeof(t_data));
    return (new_parsing_node);
}

int ft_loop_quote(char *str, int i)
{
    char    quote_type;

    quote_type = '\'';
    if (str[i] == '\"')
        quote_type = '\"';
    i += 1;
    while (str[i] && str[i] != quote_type)
        i++;
    return (i);
}

int ft_loop_redirection(char *str, int i)
{
    i += 1;
    while (str[i] && (str[i] == '<' || str[i] == '>'))
        i++;
    return (i);
}

t_parse *t_parse_lstnew(char *arg)
{
    t_parse *new_parse_node;

    new_parse_node = (t_parse *)malloc(sizeof(t_parse));
    if (!new_parse_node)
        return (NULL);
    ft_bzero(new_parse_node, sizeof(t_parse));
    new_parse_node->arg = arg;
    return (new_parse_node);
}

void t_parse_lstadd_back(t_parse **lst, t_parse *new)
{
    t_parse *head;

    if (!(*lst))
        *lst = new;
    else
    {
        head = *lst;
        while (head->next)
            head = head->next;
        head->next = new;
    }
}

int ft_loop_start(char *str, int i)
{
    while (str[i] && str[i] == ' ')
        i++;
    return (i);
}

t_parse *ft_make_parse_node_arg(t_parse *parse_node, char *str, int start, int i)
{
    t_parse *new_parse_node;

    while (str[i])
    {
        while (str[i] && str[i] != ' ' && str[i] != '<' && str[i] != '>')
        {
            if (str[i] == '\'' || str[i] == '\"')
                i = ft_loop_quote(str, i);
            i++;
        }
        if (start == i && (str[i] == '<' || str[i] == '>'))
            i = ft_loop_redirection(str, i);
        if (i)
        {
            new_parse_node = t_parse_lstnew(ft_substr(str, start, i - start));
            if (!new_parse_node)
                return (parse_node);
            t_parse_lstadd_back(&parse_node, new_parse_node);
        }
        start = ft_loop_start(str, i);
        i = start;
    }
    return (parse_node);
}

int ft_get_parse_node_type(char *str)
{
    if (!ft_strcmp(str, "<"))
        return (t_IN);
    else if (!ft_strcmp(str, ">"))
        return (t_OUT);
    else if (!ft_strcmp(str, ">>"))
        return (t_APPEND);
    else if (!ft_strcmp(str, "<<"))
        return (t_HEREDOC);
    else
        return (CMD);
}

t_parse *ft_insert_parse_node_type(t_parse *parse_node)
{
    t_parse *p;
    int     type;

    p = parse_node;
    while (p)
    {
        type = ft_get_parse_node_type(p->arg);
        p->type = type;
        if (type)
        {
            p = p->next;
            if (!p)
            {
                printf("Error : No File Name\n");
                return (parse_node);
            }
        }
        p = p->next;
    }
    return (parse_node);
}

t_parse *ft_make_parse_node(char *str)
{
    t_parse *parse_node;

    parse_node = NULL;
    parse_node = ft_make_parse_node_arg(parse_node, str, 0, 0);
    parse_node = ft_insert_parse_node_type(parse_node);
    return (parse_node);
}

t_rd    *t_rd_lstnew(t_parse *p)
{
    t_rd *new_rd_node;

    new_rd_node = (t_rd *)malloc(sizeof(t_rd));
    if (!new_rd_node)
        return (NULL);
    ft_bzero(new_rd_node, sizeof(t_rd));
    new_rd_node->type = p->type;
    new_rd_node->argument = ft_strdup(p->next->arg);
    return (new_rd_node);
}

t_data  *ft_process_redirection(t_data *new_parsing_node, t_parse *parse_node)
{
    t_parse *p;
    t_rd    *new_rd_node;

    p = parse_node;
    while (p)
    {
        if (p->type)
        {
            new_rd_node = t_rd_lstnew(p);
            t_rd_lstadd_back(&new_parsing_node->rd, new_rd_node);
            p = p->next->next;
        }
        else
            p = p->next;
    }
    return (new_parsing_node);
}

t_temp_node *ft_find_env(t_temp_node *head)
{
    t_temp_node *p;

    p = head;
    while (p)
    {
        if (p->is_quote)
        {
            if (ft_strchr(p->str, '$'))
            {
                int total_size = ft_total_size(p->str);
                char *str = (char *)malloc(sizeof(char) * (total_size + 1));
                p->str = ft_env_convert_process(p->str, str);
            }
        }
        p = p->next;
    }
    return (head);
}

t_parse    *ft_quota_env_convert(t_parse *parse_node)
{
    t_parse     *p;
    t_temp_node *head;

    head = NULL;
    p = parse_node;
    while (p)
    {
        head = ft_divied_quote(p->arg, head);
        head = ft_find_env(head);
        free(p->arg);
        p->arg = ft_create_new_argv(head);
        t_temp_node_lst_clear(&head);
        p = p->next;
    }
    return (parse_node);
}

int t_parse_lstsize(t_parse *parse_node)
{
    t_parse *p;
    int     size;

    p = parse_node;
    size = 0;
    while (p)
    {
        if (p->type)
            p = p->next->next;
        else
        {
            size++;
            p = p->next;
        }
    }
    return (size);
}

char    **ft_make_argv(t_parse *parse_node)
{
    t_parse *p;
    char    **new_argv;
    int     lst_size;

    lst_size = t_parse_lstsize(parse_node);
    if (!lst_size)
        return (0);
    new_argv = (char **)malloc(sizeof(char *) * (lst_size + 1));
    if (!new_argv)
        return (NULL);
    p = parse_node;
    lst_size = 0;
    while (p)
    {
        if (p->type)
            p = p->next->next;
        else
        {
            new_argv[lst_size++] = ft_strdup(p->arg);
            p = p->next;
        }
    }
    new_argv[lst_size] = NULL;
    return (new_argv);
}

void    t_parse_lst_delone(t_parse *lst)
{
    if (!lst)
        return ;
    if (lst)
    {
        if (lst->arg)
        {
            free(lst->arg);
            lst->arg = NULL;
        }
        lst->next = NULL;
        free(lst);
        lst = NULL;
    }
}

void	t_parse_lstclear(t_parse **lst)
{
    t_parse	*temp;

    if (!(*lst))
        return ;
    while (*lst)
    {
        temp = (*lst)->next;
        t_parse_lst_delone(*lst);
        *lst = temp;
    }
    *lst = NULL;
}

t_data *ft_parse(char *str)
{
    t_data  *new_parsing_node;
    t_parse *parse_node;

    new_parsing_node = ft_new_parsing_node();
    if (!new_parsing_node)
        return (NULL);
    parse_node = ft_make_parse_node(str);
    parse_node = ft_quota_env_convert(parse_node);
    if (!parse_node)
    {
        free(new_parsing_node);
        return (NULL);
    }
    if (ft_strchr(str, '<') || ft_strchr(str, '>'))
        new_parsing_node = ft_process_redirection(new_parsing_node, parse_node);
    if (!new_parsing_node)
    {
        free(new_parsing_node);
        return (NULL);
    }
    new_parsing_node->argv = ft_make_argv(parse_node);
    t_parse_lstclear(&parse_node);
    return (new_parsing_node);
}

t_data *ft_parsing_process(char *line)
{
    t_data  *parsing_node;
    t_data  *new_parsing_node;
    char    **strs;
    int     i;

    strs = upd_split(line, '|');
    if (!strs)
        return (NULL);
    parsing_node = NULL;
    i = 0;
    while (strs[i])
    {
        new_parsing_node = ft_parse(strs[i]);
        if (!new_parsing_node)
        {
            ft_double_free(strs);
            return (NULL);
        }
        t_data_lstadd_back(&parsing_node, new_parsing_node);
        i++;
    }
    ft_double_free(strs);
    return (parsing_node);
}

void ft_make_path(t_data *parsing_data)
{
    char *get_env_path;
    char **env_path;
    char *path;
    int	i;

    get_env_path = getenv("PATH");
    env_path = upd_split(get_env_path, ':');
    i = 0;
    while (env_path[i])
    {
        // free 해줘야함
        path = ft_strjoin(env_path[i], "/");
        path = ft_strjoin(path, *(parsing_data->argv));
        if (!access(path, X_OK))
        {
            parsing_data->path = path;
            parsing_data = parsing_data->next;
            if (!parsing_data)
                return ;
            i = 0;
        }
        else
            i++;
    }
}

char *ft_get_line()
{
    char *line;

    line = readline("> ");
    if (!line)
        exit(EXIT_FAILURE);
    if (line)
        add_history(line);
    return (line);
}
