/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.kr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/31 16:06:50 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/03/31 16:07:14 by kyeonkim         ###   ########seoul.kr  */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*
error message defined by user
- command not found
- syntax error
*/
void	ft_defined_error(char *error_message, char *arg)
{
	write(STDERR_FILENO, error_message, ft_strlen(error_message));
	if (arg)
	{
		write(STDERR_FILENO, "\'", 1);
		write(STDERR_FILENO, arg, ft_strlen(arg));
		write(STDERR_FILENO, "\'", 1);
		write(STDERR_FILENO, "\n", 1);
		if (ft_strcmp(arg, "newline"))
			free(arg);
	}
	else
		write(STDERR_FILENO, "\'newline\'\n", ft_strlen("\'newline\'\n"));
}

void	ft_standard_error(char *argv)
{
	perror(argv);
}

char	*ft_make_err_arg(char *arg)
{
	int		type;
	int		start;
	size_t	len;
	int		i;

	len = 2;
	i = 0;
	if (arg[i] == '<')
		type = IN;
	else if (arg[i] == '>')
		type = OUT;
	else
		return ("newline");
	i++;
	if ((arg[i] == '<' && type == IN) || (arg[i] == '>' && type == OUT))
		start = 2;
	else
		start = 1;
	if (type == IN)
		len = 3;
	return (ft_substr(arg, start, len));
}
