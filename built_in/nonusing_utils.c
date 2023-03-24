// static int env_lstsize(t_env *lst)
// {
// 	int count;

// 	count = 0;
// 	while (lst)
// 	{
// 		count++;
// 		lst = lst->next;
// 	}
// 	return (count);
// }

// static void swap(char **s1, char **s2)
// {
// 	char *temp;

// 	temp = *s1;
// 	*s1 = *s2;
// 	*s2 = temp;
// }

// static char **double_ptr_dup(char **src)
// {
// 	int src_len;
// 	char **cp_src;

// 	src_len = 0;
// 	while (*(src + src_len))
// 		src_len++;
// 	cp_src = (char **)malloc(sizeof(char *) * (src_len + 1));
// 	if (!cp_src)
// 		return (0);
// 	while (*src)
// 		*cp_src++ = ft_strdup(*src++);
// 	*cp_src = NULL;
// 	cp_src = cp_src - src_len;
// 	return (cp_src);
// }

// static void sort_export(char **ft_env)
// {
// 	int i;
// 	int j;

// 	i = 0;
// 	while (ft_env[i])
// 	{
// 		j = i + 1;
// 		while (ft_env[j])
// 		{
// 			if (ft_strcmp(ft_env[i], ft_env[j]) > 0)
// 				swap(&(ft_env[i]), &(ft_env[j]));
// 			j++;
// 		}
// 		i++;
// 	}
// }

// void print_env(char **ft_env)
// {
// 	char **temp_env;
// 	int i;

// 	temp_env = double_ptr_dup(ft_env);
// 	sort_export(temp_env);
// 	i = 0;
// 	while (temp_env[i])
// 	{
// 		printf("%s\n", temp_env[i]);
// 		i++;
// 	}
// 	ft_double_free(temp_env);
// }

// char **ft_list_to_arr(t_env *custom_env)
// {
// 	char	**temp_arr;
// 	int		i;

// 	temp_arr = (char **)malloc(sizeof(char *) * (env_lstsize(custom_env) + 1));
// 	if (!temp_arr)
// 		return (NULL);
// 	i = 0;
// 	while (custom_env)
// 	{
// 		temp_arr[i] = ft_strdup(custom_env->content);
// 		custom_env = custom_env->next;
// 		i++;
// 	}
// 	temp_arr[i] = NULL;
// 	return (temp_arr);
// }

// size_t count_total_size(char *str)
// {
// 	size_t total_len;
// 	int flag[2];

// 	total_len = 0;
// 	ft_bzero((void *)flag, sizeof(int) * 2);
// 	while (*str)
// 	{
// 		if (!flag[0] && !flag[1] && *str != '\'' && *str != '\"')
// 		{
// 			str += count_size(str, flag);
// 			total_len++;
// 		}
// 		if (*str == '\'' || *str == '\"')
// 		{
// 			quote_flag(*str, flag);
// 			str++;
// 			str += count_size(str, flag) + 1;
// 			total_len++;
// 		}
// 	}
// 	return (total_len);
// }

// char *ft_parsing_env(char *str)
// {
// 	int		flag[2];
// 	char	**result;
// 	size_t	size;
// 	int		i;
// 	size_t	total_size;

// 	total_size = count_total_size(str);
// 	ft_bzero((void *)flag, sizeof(int) * 2);
// 	result = (char **)malloc(sizeof(char *) * (total_size + 1));
// 	i = 0;
// 	while (*str)
// 	{
// 		if (!flag[SINGLE] && !flag[DOUBLE] && *str != '\'' && *str != '\"')
// 		{
// 			size = count_size(str, flag);
// 			result[i++] = trim_env(str, 0, size);
// 			str += size;
// 		}
// 		if (*str == '\'' || *str == '\"')
// 		{
// 			quote_flag(*str, flag);
// 			str++;
// 			size = count_size(str, flag);
// 			result[i++] = trim_env(str, 0, size);
// 			str += size + 1;
// 		}
// 	}
// 	result[i] = NULL;
//     test_print_loop_str(result);
// 	return (upd_strjoin(total_size, result));
// }