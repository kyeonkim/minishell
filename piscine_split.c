/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   upd_piscine_split.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/10/11 22:07:43 by daewoole          #+#    #+#             */
/*   Updated: 2023/03/21 16:44:46 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/minishell.h"

int upd_not_charset(char c, char *charset)
{
	int i;

	i = 0;
	while (charset[i] != '\0')
	{
		if (c == charset[i])
			return (0);
		i++;
	}
	if (c == '\0')
		return (0);
	return (1);
}

int upd_word_count(char *str, char *charset)
{
	int i;
	int wordcount;
	int flag[2];

	i = 0;
	wordcount = 0;
	ft_bzero(flag, sizeof(int) * 2);
	while (str[i] != '\0')
	{
		if (str[i] == '\'' || str[i] == '\"')
			quote_flag(str[i], flag);
		if (!flag[0] && !flag[1] && upd_not_charset(str[i], charset) && !upd_not_charset(str[i + 1], charset))
			wordcount++;
		i++;
	}
	return (wordcount);
}

int upd_strcpy(char *dest, char *src, char *charset, int j)
{
	int i;

	i = 0;
	while (upd_not_charset(src[i], charset) == 1)
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (j);
}

void excute_split(char **result, char *str, char *charset, int i)
{
	int j;
	int word;
	int	flag[2];

	word = 0;
	ft_bzero(flag, sizeof(int) * 2);
	while (str[i])
	{
		if (upd_not_charset(str[i], charset) == 0)
			i++;
		else
		{
			j = 0;
			while (str[j] && (flag[0] || flag[1] || upd_not_charset(str[j], charset)))
			{
				if (str[j] == '\'' || str[j] == '\"')
					quote_flag(str[j], flag);
				j++;
			}
			result[word] = (char *)malloc(sizeof(char) * (j + 1));
			if (!result[word])
				ft_malloc_exit();
			i += upd_strcpy(result[word++], str + i, charset, j);
		}
	}
}

char **upd_piscine_split(char *str, char *charset)
{
	char **result;
	int word;

	word = upd_word_count(str, charset);
	result = (char **)malloc(sizeof(char *) * (word + 1));
	if (!result)
		ft_malloc_exit();
	result[word] = NULL;
	excute_split(result, str, charset, 0);
	return (result);
}
