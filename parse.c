#include "include/minishell.h"

t_data *add_node()
{
    t_data *node;

    node = (t_data *)malloc(sizeof(t_data));
    if (!node)
        return (NULL);
    ft_bzero(node, sizeof(t_data));
    return (node);
}

void t_rd_lstadd_back(t_rd **lst, t_rd *new)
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

void lstadd_back(t_data **lst, t_data *new)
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

int get_redirection_type(char *str)
{
    if (!ft_strcmp(str, "<"))
        return (IN);
    else if (!ft_strcmp(str, ">"))
        return (OUT);
    else if (!ft_strcmp(str, "<<"))
        return (HEREDOC);
    else if (!ft_strcmp(str, ">>"))
        return (APPEND);
    else
        return (0);
}

int find_redirections(t_data *node, char **redirection_data)
{
    t_rd *temp;
    int i;

    i = 0;
    node->rd = NULL;
    while (redirection_data[i])
    {
        if (ft_strchr(redirection_data[i], '<') || ft_strchr(redirection_data[i], '>'))
        {
            temp = (t_rd *)malloc(sizeof(t_rd));
            if (!temp)
                return (ERROR);
            ft_bzero(temp, sizeof(t_rd));
            temp->type = get_redirection_type(redirection_data[i]);
            if (redirection_data[i + 1])
            {
                i++;
                temp->argument = ft_strdup(redirection_data[i]);
            }
            t_rd_lstadd_back(&(node->rd), temp);
        }
        i++;
    }
    return (SUCCESS);
}

int ft_redirection_count(char *str)
{
    int count;

    count = 0;
    while (*str)
    {
        if ((!not_charset(*str, '<') && not_charset(*(str + 1), '<') && not_charset(*(str + 1), ' ')) \
        || (!not_charset(*str, '>') && not_charset(*(str + 1), '>') && not_charset(*(str + 1), ' ')))
            count++;
        str++;
    }
    return (count);
}

char *put_space(char *src)
{
    int src_len;
    char *cp_src;
    int i;
    int j;

    src_len = ft_strlen(src);
    cp_src = malloc(sizeof(char) * (src_len + ft_redirection_count(src) + 1));
    if (!cp_src)
        return (NULL);
    i = 0;
    j = 0;
    while (src[j])
    {
        if ((!not_charset(src[j], '<') && not_charset(src[j + 1], '<') && not_charset(src[j + 1], ' ')) \
        || (!not_charset(src[j], '>') && not_charset(src[j + 1], '>') && not_charset(src[j + 1], ' ')))
        {
            cp_src[i++] = src[j++];
            cp_src[i++] = ' ';
        }
        else
            cp_src[i++] = src[j++];
    }
    cp_src[i] = '\0';
    return (cp_src);
}

void double_free(char **argv)
{
    int i;

    i = 0;
    while (argv[i])
    {
        free(argv[i]);
        argv[i] = NULL;
        i++;
    }
    free(argv);
    argv = NULL;
}

size_t ft_nodelen(char **str)
{
    size_t i;

    i = 0;
    while (str[i])
        i++;
    return (i);
}

t_data *ft_argv_optimize(t_data *node)
{
    char **cmd_data;
    char **redirection_data;
    int i;
    int j;
    int k;
    
    cmd_data = (char **)ft_calloc(ft_nodelen(node->argv) + 1, sizeof(char *));
    redirection_data = (char **)ft_calloc(ft_nodelen(node->argv) + 1, sizeof(char *));
    if (cmd_data == NULL || redirection_data == NULL)
        return (NULL);
    i = 0;
    j = 0;
    k = 0;
    while (node->argv[i])
    {
        if (get_redirection_type(node->argv[i]))
        {
            redirection_data[j++] = ft_strdup(node->argv[i++]);
            if (node->argv[i] == NULL)
                break;
            redirection_data[j++] = ft_strdup(node->argv[i++]);
        }
        else
            cmd_data[k++] = ft_strdup(node->argv[i++]);
    }
    redirection_data[j] = NULL;
    cmd_data[k] = NULL;
    if (find_redirections(node, redirection_data))
        return (NULL);
    double_free(node->argv);
    double_free(redirection_data);
    node->argv = NULL;
    redirection_data = NULL;
    if (!(*cmd_data))
    {
        free(cmd_data);
        node->argv = NULL;
    }
    else
        node->argv = cmd_data;
    return (node);
}

t_data *ft_parsing_data(char *line)
{
    t_data *node;
    t_data *head;
    char **pipe;
    char *temp;
    int i;

    pipe = ft_split(line, '|');
    head = NULL;
    i = 0;
    while (pipe[i])
    {
        node = add_node();
        if (!node)
            return (NULL);
        if (ft_redirection_count(pipe[i]))
        {
            temp = pipe[i];
            pipe[i] = put_space(pipe[i]);
            free(temp);
            if (!pipe[i])
            {
                free(node);
                return (NULL);
            }
        }
        node->argv = ft_split(pipe[i], ' ');
        if (!(*node->argv))
            return (NULL);
        node = ft_argv_optimize(node);
        if (!node)
            return (NULL);
        lstadd_back(&head, node);
        i++;
    }
    double_free(pipe);
    pipe = NULL;
    return (head);
}

void ft_make_path(t_data *parsing_data)
{
    char *get_env_path;
    char **env_path;
    char *path;
    int i;

    get_env_path = getenv("PATH");
    env_path = ft_split(get_env_path, ':');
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

char *get_line()
{
    char *line;

    line = readline("> ");
    if (!line)
        exit(EXIT_FAILURE);
    if (line)
        add_history(line);
    return (line);
}
