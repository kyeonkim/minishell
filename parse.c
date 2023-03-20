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
        i++;
    }
    free(argv);
}

size_t double_ptr_size(char **str)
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
    
    cmd_data = (char **)ft_calloc(double_ptr_size(node->argv) + 1, sizeof(char *));
    redirection_data = (char **)ft_calloc(double_ptr_size(node->argv) + 1, sizeof(char *));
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

typedef struct s_temp_node
{
    char                *str;
    int                 is_quote;
    struct  s_temp_node *next;
}   t_temp_node;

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

t_temp_node *parsing_env(char *str, t_temp_node *head)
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

char *ft_env_convert(char *env)
{
    t_env   *head;
    char    *value;

    head = g_global.custom_env;
    while (head)
    {
        if (!ft_strcmp(head->key, env))
        {
            value = ft_strdup(head->value);
            free(env);
            return (value);
        }
        head = head->next;
    }
    value = (char *)malloc(sizeof(char) * 1);
    value[0] = '\0';
    free(env);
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
    char *env;

    env = NULL;
    while (str[size] != '$')
        size++;
    end = 1;
    while (str[size + end] && ft_check_env(str[size + end]))
        end++;
    env = ft_substr(str, size + 1, end - 1);
    // printf("env : %s\n", env);
    size += end;
    while (str[size])
        size++;
    env = ft_env_convert(env);
    size += ft_strlen(env) - end;
    free(env);
    // printf("size : %d, end : %d\n", size, end);
    return (size);
}

char *ft_env_convert_process(char *bf_s, char *af_s)
{
    int size = 0;
    int end = 0;
    int i = 0;
    char *env;

    env = NULL;
    while (bf_s[size] != '$')
    {
        af_s[size] = bf_s[size];
        size++;
    }
    end = 1;
    while (bf_s[size + end] && ft_check_env(bf_s[size + end]))
        end++;
    env = ft_substr(bf_s, size + 1, end - 1);
    env = ft_env_convert(env);
    i = 0;
    while (env[i])
    {
        af_s[size + i] = env[i];
        i++;
    }
    while (bf_s[size + end])
    {
        af_s[size + i] = bf_s[size + end];
        size++;
    }
    free(bf_s);
    free(env);
    return (af_s);
}

/*
is_quote : 2, str : export
is_quote : 2, str : test=
is_quote : 0, str : no path : $PATH , 
is_quote : 1, str : path :$PATH asd 
is_quote : 2, str : GG
*/
// is_quote : 1, str : path :$PATH asd 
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


//3. 하나의 문자열을 (‘,”, 없는 것으로 나눔)
// export test123="""'12""3"""abc
// export test='no path : $PATH , '"path : $PATH"GG
void    ft_argv_convert(char **argv)
{
    int         i;
    t_temp_node *head;
    // char        **new_argv;

    i = 0;
    while (argv[i])
    {
        head = parsing_env(argv[i], NULL);
        head = ft_env_process(head);
        // new_argv = ft_redirection_process(head);
        test_print_t_temp_node(head);
        i++;
    }
}

/*
    1. Pipe 로 나눔
    2. 공백으로 나눔(“,’ 무시) - 여기까지 split 으로 되어 있음.
    3. 하나의 문자열을 (‘,”, 없는 것으로 나눔)
    4. ‘ 이면 $[환경변수] 그대로 출력. “, 또는 없는 부분이면 $[환경변수] 을 기준으로 문자열을 나눔.
    5. 나눈 문자열에서 환경변수 부분을 변환.
    6. 리다이액션이 '," 안에 있다면 그대로 넣고 아니라면 t_rd 에 타입과 문자열을 넣고 해당 인덱스를 지움.
    7. 3,4 에서 나눈 것을 join 하여 공백으로 나눈 상태로 돌아감.
*/

// ft_parsing_process 수정할 예정 - kyeonkim(03.21)
// line 에 pipe 가 있을 때,
// line 에 pipe 가 없을 때
// redirection 에 space 를 넣을 때 >lsb>lsa 를 > lsb > lsa 로 만들어준다. (current_state : > lsb> lsa) - kyeonkim(03.21)
t_data *ft_parsing_process(char *line)
{
    t_data *node;
    t_data *head;
    char **temp_strs;
    char *temp;
    int i;

    head = NULL;
    i = 0;
    temp_strs = ft_split(line, '|');
    // double pointer 는 index가 아닌 point address를 이용하자. index 는 NULL 처리하기 너무 어려움. kyeonkim(03.21)
    // (해당 주소를 그대로 사용하는 것이 아닌 해당 주소를 복사하여 사용하자. 그래야 free 할 때 오류가 없다.)
    while (temp_strs[i]) 
    {
        // ft_redirection_put_space ============================= start
        if (ft_redirection_count(temp_strs[i]))
        {
            temp = temp_strs[i];
            temp_strs[i] = put_space(temp_strs[i]);
            free(temp);
            if (!temp_strs[i])
                return (NULL);
        }
        // ======================================================= end
        // ft_make_argv ========================================== start
        node = ft_add_node();
        if (!node)
            return (NULL);
        node->argv = ft_split(temp_strs[i], ' ');
        if (!(*node->argv))
        {
            free(node);
            return (NULL);
        }
        ft_argv_convert(node->argv);
        lstadd_back(&head, node);
        // ========================================================= end
        i++;
    }
    double_free(temp_strs);
    temp_strs = NULL;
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
