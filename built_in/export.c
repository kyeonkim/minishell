#include "../include/minishell.h"

static void swap(char **s1, char **s2)
{
	char *temp;

	temp = *s1;
	*s1 = *s2;
	*s2 = temp;
}

static char **double_ptr_dup(char **src)
{
	int src_len;
	char **cp_src;

	src_len = 0;
	while (*(src + src_len))
		src_len++;
	cp_src = (char **)malloc(sizeof(char *) * (src_len + 1));
	if (!cp_src)
		return (0);
	while (*src)
		*cp_src++ = ft_strdup(*src++);
	*cp_src = NULL;
	cp_src = cp_src - src_len;
	return (cp_src);
}

static void sort_export(char **env)
{
	int i;
	int j;

	i = 0;
	while (env[i])
	{
		j = i + 1;
		while (env[j])
		{
			if (ft_strcmp(env[i], env[j]) > 0)
				swap(&(env[i]), &(env[j]));
			j++;
		}
		i++;
	}
}

void print_env(char **env)
{
	char **temp_env;
	int i;

	temp_env = double_ptr_dup(env);
	sort_export(temp_env);
	i = 0;
	while (temp_env[i])
	{
		printf("%s\n", temp_env[i]);
		i++;
	}
	double_free(temp_env);
}

static int valid_data(char *str)
{
	while (*str && *str != '=')
	{
		if (!ft_isalnum(*str) && *str != '_')
			return (1);
		str++;
	}
	return (0);
}

void env_lstadd_back(t_env **lst, t_env *new)
{
	t_env *temp;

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

t_env *env_lstnew(char *content)
{
    t_env *new_node;
    char *temp;

    new_node = (t_env *)malloc(sizeof(t_env));
    if (!new_node)
        return (NULL);
    temp = ft_strchr(content, '=');
    new_node->content = ft_strdup(content);
    new_node->key = ft_substr(content, 0, temp - content);
    new_node->value = ft_substr(content, temp - content + 1, ft_strlen(content) - (temp - content));
    new_node->next = NULL;
    return (new_node);
}

static int env_lstsize(t_env *lst)
{
	int count;

	count = 0;
	while (lst)
	{
		count++;
		lst = lst->next;
	}
	return (count);
}

char **ft_list_to_arr(t_env *custom_env)
{
	char **temp_arr;
	int i;

	temp_arr = (char **)malloc(sizeof(char *) * (env_lstsize(custom_env) + 1));
	if (!temp_arr)
		return (NULL);
	i = 0;
	while (custom_env)
	{
		temp_arr[i] = ft_strdup(custom_env->content);
		custom_env = custom_env->next;
		i++;
	}
	temp_arr[i] = NULL;
	return (temp_arr);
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

size_t count_total_size(char *str)
{
	size_t total_len;
	int flag[2];

	total_len = 0;
	ft_bzero((void *)flag, sizeof(int) * 2);
	while (*str)
	{
		if (*str == '\'' || *str == '\"')
		{
			quote_flag(*str, flag);
			str++;
			str += count_size(str, flag);
			total_len++;
		}
		str++;
		if (!flag[0] && !flag[1] && *str != '\'' && *str != '\"')
		{
			str += count_size(str, flag);
			total_len++;
		}
	}
	return (total_len);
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

char *parsing_env(char *str)
{
	int		flag[2];
	char	**result;
	size_t	size;
	int		i;
	size_t	total_size;

	total_size = count_total_size(str);
	ft_bzero((void *)flag, sizeof(int) * 2);
	result = (char **)malloc(sizeof(char *) * (total_size + 1));
	i = 0;
	while (*str)
	{
		if (!flag[SINGLE] && !flag[DOUBLE] && *str != '\'' && *str != '\"')
		{
			size = count_size(str, flag);
			result[i++] = trim_env(str, 0, size);
			str += size;
		}
		if (*str == '\'' || *str == '\"')
		{
			quote_flag(*str, flag);
			str++;
			size = count_size(str, flag);
			result[i++] = trim_env(str, 0, size);
			str += size + 1;
		}
	}
	result[i] = NULL;
	return (p_ft_strjoin(total_size, result));
}

// export test123="""'12""3"""

void export(t_data *parsing_data)
{
	int i;
	t_env *new_node;
	char **temp_env;

	i = 1;
	while (parsing_data->argv[i])
	{
		if (valid_data(parsing_data->argv[i]))
			return;
		parsing_data->argv[i] = parsing_env(parsing_data->argv[i]);
		new_node = env_lstnew(parsing_data->argv[i]);
		env_lstadd_back(&g_global.custom_env, new_node);
		i++;
	}
	if (i == 1)
	{
		temp_env = ft_list_to_arr(g_global.custom_env);
		print_env(temp_env);
		double_free(temp_env);
	}
}