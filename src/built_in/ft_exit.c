/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/04/01 15:25:19 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/04/01 15:49:08 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_is_num(char *str)
{
	while (*str)
	{
		if (!ft_isdigit(*str))
			return (0);
		str++;
	}
	return (1);
}

void	ft_exit_error(int flag)
{
	if (flag == NUMERIC_REQUIRED)
	{
		write(STDERR_FILENO, "exit\n", ft_strlen("exit\n"));
		write(STDERR_FILENO, "numeric argument required\n", \
		ft_strlen("numeric argument required\n"));
		g_exit_state = 255;
		exit(255);
	}
	else if (flag == TOO_MANY_ARGUMENTS)
	{
		write(STDERR_FILENO, "exit\n", ft_strlen("exit\n"));
		write(STDERR_FILENO, "too many arguments\n", \
		ft_strlen("too many arguments\n"));
		g_exit_state = 1;
	}
}

int	ft_validate_exit_arg(t_data *parsing_data, int *flag)
{
	int	i;

	if (parsing_data->argv[1] && !ft_is_num(parsing_data->argv[1]))
		*flag = NUMERIC_REQUIRED;
	i = 1;
	while (parsing_data->argv[i])
	{
		if (i >= 2 && *flag != NUMERIC_REQUIRED)
		{
			*flag = TOO_MANY_ARGUMENTS;
			break ;
		}
		i++;
	}
	return (*flag);
}

void	ft_malloc_exit(void)
{
	g_exit_state = errno;
	perror(NULL);
	exit(errno);
}

void	ft_exit(t_data *parsing_data)
{
	int	flag;

	flag = NONE_ERR;
	if (parsing_data && ft_validate_exit_arg(parsing_data, &flag))
		ft_exit_error(flag);
	else
	{
		if (parsing_data && parsing_data->argv[1])
		{
			printf("exit \n");
			g_exit_state = (unsigned char)ft_atoi(parsing_data->argv[1]);
			exit(ft_atoi(parsing_data->argv[1]));
		}
		else
		{
			printf("exit \n");
			g_exit_state = errno;
			exit(errno);
		}
	}
}
