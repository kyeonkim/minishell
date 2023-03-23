#include "include/minishell.h"

void	ft_echo(t_data *parsing_data)
{
	int	i;

	i = 1;
	if (!ft_strcmp(parsing_data->argv[1], "-n"))
		i = 2;
	while (parsing_data->argv[i])
	{
		if (!ft_strcmp(parsing_data->argv[i], "$?"))
			printf("%d", g_global.status);
		else
			printf("%s", parsing_data->argv[i]);
		i++;
		if (parsing_data->argv[i])
			printf(" ");
		else if (!parsing_data->argv[i] && ft_strcmp(parsing_data->argv[1], "-n"))
			printf("\n");
	}
}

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