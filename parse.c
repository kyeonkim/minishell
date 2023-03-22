#include "include/minishell.h"

t_data *ft_add_node()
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

int ft_get_redirection_type(char *str)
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

int ft_find_redirections(t_data *node, char **redirection_data)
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
            temp->type = ft_get_redirection_type(redirection_data[i]);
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

char *ft_put_space(char *src)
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

size_t ft_double_ptr_size(char **str)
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
    
    cmd_data = (char **)ft_calloc(ft_double_ptr_size(node->argv) + 1, sizeof(char *));
    redirection_data = (char **)ft_calloc(ft_double_ptr_size(node->argv) + 1, sizeof(char *));
    if (cmd_data == NULL || redirection_data == NULL)
        return (NULL);
    i = 0;
    j = 0;
    k = 0;
    while (node->argv[i])
    {
        if (ft_get_redirection_type(node->argv[i]))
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
    if (ft_find_redirections(node, redirection_data))
        return (NULL);
    ft_double_free(node->argv);
    ft_double_free(redirection_data);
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

t_temp_node *ft_parsing_env(char *str, t_temp_node *head)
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

void test_print_t_temp_node(t_temp_node *head)
{
    t_temp_node *p;

    p = head;
    while (p)
    {
        printf("is_quote : %d, str : %s\n", p->is_quote, p->str);
        p = p->next;
    }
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
    // printf("ft_env : %s\n", ft_env);
    size += end;
    while (str[size])
        size++;
    ft_env = ft_env_convert(ft_env);
    size += ft_strlen(ft_env) - end;
    free(ft_env);
    // printf("size : %d, end : %d\n", size, end);
    return (size);
}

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

t_temp_node *ft_env_process(t_temp_node *head)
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
                // (void)total_size;
                char *str = (char *)malloc(sizeof(char) * (total_size + 1));
                p->str = ft_env_convert_process(p->str, str);
            }
        }
        p = p->next;
    }
    return (head);
}

// char    *ft_redirection_process(t_temp_node *head)
// {
//     char        **new_argv;
//     t_temp_node *p;

//     p = head;
//     while (p)
//     {
//         if (p->next)
//         p = p->next;
//     }
//     return (new_argv);
// }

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
	if (lst)
	{
        free(lst->str);
		free(lst);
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

//3. 하나의 문자열을 (‘,”, 없는 것으로 나눔)
// export test123="""'12""3"""abc
// export test='no path : $PATH , '"path : $PATH"GG
char    **ft_argv_convert(char **argv)
{
    int         i;
    t_temp_node *head;

    i = 0;
    while (argv[i])
    {
        head = ft_parsing_env(argv[i], NULL);
        head = ft_env_process(head);
        // new_argv = ft_redirection_process(head);
        // test_print_t_temp_node(head);
        free(argv[i]);
        argv[i] = ft_create_new_argv(head);
        t_temp_node_lst_clear(&head);
        i++;
    }
    return (argv);
}

/*
    1. Pipe 로 나눔
    2. 공백으로 나눔(“,’ 무시) - 여기까지 upd_split 으로 되어 있음.
    3. 하나의 문자열을 (‘,”, 없는 것으로 나눔)
    4. ‘ 이면 $[환경변수] 그대로 출력. “, 또는 없는 부분이면 $[환경변수] 을 기준으로 문자열을 나눔.
    5. 나눈 문자열에서 환경변수 부분을 변환.
    6. 리다이액션이 '," 안에 있다면 그대로 넣고 아니라면 t_rd 에 타입과 문자열을 넣고 해당 인덱스를 지움.
    7. 3,4 에서 나눈 것을 join 하여 공백으로 나눈 상태로 돌아감.
*/

char *ft_redirection_put_space(char *str)
{
    if (ft_redirection_count(str))
    {
        str = ft_put_space(str); // str free 필요. ft_put_space 함수 내 에서 진행
        if (!str)
            return (NULL);
    }
    return (str);
}

t_data *ft_make_argv(char *str)
{
    t_data *node;

    node = ft_add_node();
    if (!node)
        return (NULL);
    node->argv = upd_split(str, ' ');
    if (!(*node->argv))
    {
        free(node);
        return (NULL);
    }
    node->argv = ft_argv_convert(node->argv);
    return (node);
}

// ft_parsing_process 수정할 예정 - kyeonkim(03.21)
// line 에 pipe 가 있을 때,
// line 에 pipe 가 없을 때
// redirection 에 space 를 넣을 때 >lsb>lsa 를 > lsb > lsa 로 만들어준다. (current_state : > lsb> lsa) - kyeonkim(03.21)
/*
t_data *ft_parsing_process(char *line)
{
    char    **temp_strs;
    t_data  *head;
    t_data  *new_node;
    int     i;

    head = NULL;
    i = 0;
    temp_strs = upd_split(line, '|');
    if (!temp_strs)
        return (NULL);
    while (temp_strs[i]) 
    {
        temp_strs[i] = ft_redirection_put_space(temp_strs[i]);
        new_node = ft_make_argv(temp_strs[i]);
        if (!new_node)
            return (NULL);
        t_data_lstadd_back(&head, new_node);
        i++;
    }
    ft_double_free(temp_strs);
    temp_strs = NULL;
    return (head);
}
*/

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

t_parse *ft_make_parse_node_arg(t_parse *parse_node, char *str)
{
    t_parse *new_parse_node;
    int     start;
    int     i;

    start = 0;
    i = 0;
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
        new_parse_node = t_parse_lstnew(ft_substr(str, start, i - start));
        if (!new_parse_node)
            return (parse_node);
        t_parse_lstadd_back(&parse_node, new_parse_node);
        start = ft_loop_start(str, i);
        i = start;
    }
    return (parse_node);
}

void test_print_parse_node(t_parse *parse_node)
{
    t_parse *p;
    
    p = parse_node;
    while (p)
    {
        printf("parse_node\n");
        printf("\t│\n");
        printf("\t│\n");
        printf("\t┗── arg : %s\n", p->arg);
        printf("\t┗── type : %d\n", p->type);
        p = p->next;
    }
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
    parse_node = ft_make_parse_node_arg(parse_node, str);
    parse_node = ft_insert_parse_node_type(parse_node);
    // test_print_parse_node(parse_node);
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

void    t_parse_lst_delone(t_parse *lst)
{
    if (!lst)
        return ;
    if (lst)
	{
        if (lst->arg)
            free(lst->arg);
        lst->next = NULL;
		free(lst);
	}
}

t_parse *t_parse_lst_del(t_parse *p)
{
    t_parse *temp_next;

    temp_next = p->next->next;
    t_parse_lst_delone(p->next);
    t_parse_lst_delone(p);
    p = temp_next;
    return (p);
}

t_data  *ft_process_redirection(t_data *new_parsing_node, t_parse *parse_node)
{
    t_parse *p;
    t_rd    *new_rd_node;

    p = parse_node;
    while (p)
    {
        if (p->next && p->next->type)
        {
            new_rd_node = t_rd_lstnew(p->next);
            t_rd_lstadd_back(&new_parsing_node->rd, new_rd_node);
            p->next = t_parse_lst_del(p->next);
        }
        else if (p->type)
        {
            new_rd_node = t_rd_lstnew(p);
            t_rd_lstadd_back(&new_parsing_node->rd, new_rd_node);
            p->next = t_parse_lst_del(p);
        }
        else
            p = p->next;
    }
    return (new_parsing_node);
}

// ls ">file$PATH file2">file>file2
t_data *ft_parse(char *str)
{
    t_data  *new_parsing_node;
    t_parse *parse_node;

    new_parsing_node = ft_new_parsing_node();
    if (!new_parsing_node)
        return (NULL);
    parse_node = ft_make_parse_node(str);
    if (!parse_node)
    {
        free(new_parsing_node);
        return (NULL);
    }
    if (ft_strchr(str, '<') || ft_strchr(str, '>'))
        new_parsing_node = ft_process_redirection(new_parsing_node, parse_node);
    // test_print_redirection(new_parsing_node);
    // test_print_parse_node(parse_node);
    // new_parsing_node = ft_env_process(new_parsing_node, parse_node);
    if (!new_parsing_node)
    {
        free(new_parsing_node);
        return (NULL);
    }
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
