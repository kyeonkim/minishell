#include "minishell.h"

t_data *add_node()
{
    t_data *node;

    node = (t_data *)malloc(sizeof(t_data));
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

void find_redirections(t_data *node, char **redirection_data)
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
            ft_bzero(temp, sizeof(t_rd));
            temp->type = get_redirection_type(redirection_data[i++]);
            if (redirection_data[i])
                temp->file_name = ft_strdup(redirection_data[i]);
            t_rd_lstadd_back(&(node->rd), temp);
        }
        i++;
    }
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

// >        >out 에러 처리 해야함.
char *put_space(char *src)
{
    int src_len;
    char *cp_src;
    int i;
    int j;

    src_len = ft_strlen(src);
    cp_src = malloc(sizeof(char) * (src_len + ft_redirection_count(src) + 1));
    if (!cp_src)
        return (0);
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
// memo : argv_divide
t_data *ft_argv_optimize(t_data *node)
{
    char **cmd_data = NULL;
    char **redirection_data = NULL;
    int i = 0, j = 0, k = 0;

    int argc = ft_nodelen(node->argv);
    if (argc <= 0)
        return (node);
    cmd_data = (char **)calloc(argc + 1, sizeof(char *));
    redirection_data = (char **)calloc(argc + 1, sizeof(char *));
    if (cmd_data == NULL || redirection_data == NULL)
        return (node);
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
    find_redirections(node, redirection_data);
    double_free(node->argv);
    double_free(redirection_data);
    node->argv = cmd_data;
    return (node);
}

t_data *ft_parsing_data(char *line)
{
    t_data *node;
    t_data *head;
    char **pipe;
    char *temp;

    pipe = ft_split(line, '|');
    head = NULL;
    while (*pipe)
    {
        node = add_node();
        if (ft_redirection_count(*pipe))
        {
            temp = *pipe;
            *pipe = put_space(*pipe);
            free(temp);
        }
        node->argv = ft_split(*pipe, ' ');
        node = ft_argv_optimize(node);
        lstadd_back(&head, node);
        pipe++;
    }
    return (head);
}

char *ft_make_path(char *argv)
{
    char *get_path;
    char **path;
    int i;
    char *node;

    get_path = getenv("PATH");
    path = ft_split(get_path, ':');
    i = 0;
    while (path[i])
    {
        node = ft_strjoin(path[i], "/");
        node = ft_strjoin(node, argv);
        if (!access(node, X_OK))
            return (node);
        i++;
    }
    return (NULL);
}

char *get_line()
{
    char *line;

    line = NULL;
    if (line)
    {
        free(line);
        line = NULL;
    }
    line = readline("> ");
    if (!line)
        exit(EXIT_SUCCESS);
    if (line)
        add_history(line);
    return (line);
}
