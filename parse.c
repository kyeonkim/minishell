#include "minishell.h"

t_data *add_node()
{
    t_data *node;

    node = (t_data *)malloc(sizeof(t_data));
    return (node);
}

void	lstadd_back(t_data **lst, t_data *new)
{
	t_data	*head;

	if (!(*lst))
		*lst = new;
	else
	{
		head = *lst;
		while (head -> next)
			head = head -> next;
		head -> next = new;
	}
}

// cat data.txt | awk '{print $1 $2}'
// cat data.txt | awk "{print $1 $2}"
t_data *ft_parsing_data(char *line)
{
    t_data *temp;
    t_data *head;
    char **pipe;

    pipe = ft_split(line, '|');
    head = NULL;
    while (*pipe)
    {
        temp = add_node();
        temp->argv = ft_split(*pipe, ' ');
        lstadd_back(&head, temp);
        pipe++;
    }
    return (head);
}

// echo "'a'b"c" " -e
// -> cat abc -e | echo ab   c

char    *ft_make_path(char *argv)
{
    char *get_path;
    char **path;
    int i;
    char *temp;

    get_path = getenv("PATH");
    path = ft_split(get_path, ':');
    i = 0;
    while (path[i])
    {
        temp = ft_strjoin(path[i], "/");
        temp = ft_strjoin(temp, argv);
        if (!access(temp, X_OK))
            return (temp);
        i++;
    }
    return (NULL);
}

char    *get_line()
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