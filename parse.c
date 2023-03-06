#include "minishell.h"

t_data *add_node()
{
    t_data *node;

    node = (t_data *)malloc(sizeof(t_data));
    return (node);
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

/*
void find_redirections(t_data *node)
{
    t_rd *temp;

    temp = NULL;
    while (*(node->argv))
    {
        if (ft_strchr(node->argv, '<') || ft_strchr(node->argv, '>'))
        {
            node->rd = (t_rd *)malloc(sizeof(t_rd));
            if (temp)
                temp->next = node->rd;
            if (!ft_strcmp(*(node->argv), "<"))
                node->rd->type = IN;
            else if (!ft_strcmp(*(node->argv), ">"))
                node->rd->type = OUT;
            else if (!ft_strcmp(*(node->argv), "<<"))
                node->rd->type = HEREDOC;
            else if (!ft_strcmp(*(node->argv), ">>"))
                node->rd->type = APPEND;
            temp = node->rd;
        }
        (node->argv)++;
    }
}
*/
// int not_charset(char c, char charset)
// {
// 	if (c == charset)
// 		return (0);
// 	if (c == '\0')
// 		return (0);
// 	return (1);
// }

//ls < out >> sdfsd << sdlfkjsdjk

int     ft_redirection_count(char *str)
{
    int     count;

    count = 0;
    while (*str)
    {
        if ((!not_charset(*str, '<') && not_charset(*(str + 1), '<') && not_charset(*(str + 1), ' ')) \
        || !(not_charset(*str, '>') && not_charset(*(str + 1), '>') && not_charset(*(str + 1), ' ')))
            count++;
        str++;
    }
    return (count);
}

char	*put_space(char *src)
{
	int		src_len;
	char	*cp_src;

    src_len = ft_strlen(src);
	cp_src = malloc(sizeof(char) * (src_len + ft_redirection_count(src) + 1));
	if (!cp_src)
		return (0);
	while (*src)
    {
        if ((!not_charset(*src, '<') && not_charset(*(src + 1), '<') && not_charset(*(src + 1), ' ')) \
        || !(not_charset(*src, '>') && not_charset(*(src + 1), '>') && not_charset(*(src + 1), ' ')))
            *cp_src++ = ' ';
        else
		    *cp_src++ = *src++;
    }
	*cp_src = '\0';
	cp_src = cp_src - src_len;
	return (cp_src);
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
        node->rd = NULL;
        // find_redirections(node);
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
