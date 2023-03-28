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

// test case
// $ 랑 쿼터 처리해야함.
// ft_echo "skljfslkdjflkjsdfkj"
// ft_echo $?
// ft_echo $PATH
// ft_echo
// ft_echo jklkjksjfsldkj lksj fldjsa jlsd lklfsdlj
// ft_echo sdjaflkdsj$PATH sdlfjsdlj
// ft_echo skldjfsldk$PATHldksflsdjk

// int echo_not_charset(char c, char charset)
// {
// 	if (c == charset)
// 		return (0);
// 	if (c == '\0')
// 		return (0);
// 	return (1);
// }

// void echo_quote_flag(char quote, int *flag)
// {	
// 	if (!flag[SINGLE] && quote == '\"' && !flag[DOUBLE])
// 		flag[DOUBLE] = 1;
// 	else if (!flag[SINGLE] && quote == '\"' && flag[DOUBLE])
// 		flag[DOUBLE] = 0;
// 	else if (!flag[DOUBLE] && quote == '\'' && !flag[SINGLE])
// 		flag[SINGLE] = 1;
// 	else if (!flag[DOUBLE] && quote == '\'' && flag[SINGLE])
// 		flag[SINGLE] = 0;
// }

// int echo_word_count(char const *s)
// {
// 	int i;
// 	int wordcount;
// 	int flag[2];

// 	i = 0;
// 	wordcount = 0;
// 	ft_bzero(flag, sizeof(int) * 2);
// 	while (s[i] != '\0')
// 	{
// 		if (s[i] == '\'' || s[i] == '\"')
// 			echo_quote_flag(s[i], flag);
// 		// if (!flag[0] && !flag[1] && (echo_not_charset(s[i], c) && !echo_not_charset(s[i + 1], c)))
// 		if (!flag[0] && !flag[1])
// 			wordcount++;
// 		i++;
// 	}
// 	if (flag[0] || flag[1])
// 		wordcount++;
// 	return (wordcount);
// }

// void    ft_echo(t_data *parsing_data)
// {
// 	(void)parsing_data;
// 	return ;
//     // int     i;
//     // int     count;

//     // i = 1;
//     // // printf("parsing_data : %s\n", parsing_data->argv[i]);
//     // if (!parsing_data->argv[i])
//     //     printf("\n");
//     // while (parsing_data->argv[i])
//     // {
//     //     count = echo_word_count(parsing_data->argv[i], "");
//     //     // printf("%s ", parsing_data->argv[i]);
//     //     printf("echo_word_count : %d\n", count);
//     //     i++;
//     // }
//     // ft_echo 'abc "$PATH" gh j'abc"sf$PATH'sfsd"c
//     // [1차]
//     // 'abc "$PATH" gh j' (1)
//     // "sf$PATH'sfsd" (2)
//     // c (3)
//     // [2차]
//     // '' 안에 있는 건 ''를 제외하고 그대로 넣음
//     // "" 안에
//     // 환경 변수가 없을 경우, ""를 제외하고 그대로 넣음
//     // 환경 변수가 있을 경우, ""를 제외하고 (2)를 나눔
//     // (환경 변수 명에는 숫자, 문자, _ 를 제외하고 포함될 수 없다.)
//     // sf
//     // $PATH -> $를 제외하고 해당 키 값이 있는지 cumstom.ft_env 에서 찾아 value 값으로 바꾼다.
//     // 'sfsd
//     // [3차]
//     // (1), (2), (3) 을 합쳐서 하나의 문자열로 반환.
    
//     char *get_env = getenv("$PATHldksflsdjk");

//     printf("get_env : %s\n", get_env);
//	printf("status : %d\n", g_global.status);
//     printf("\n");
// }