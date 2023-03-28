#include "include/minishell.h"

// bash: exit: aa: numeric argument required -> bash 끝남
// bash: exit: too many arguments -> bash 안끝남

int ft_is_num(char *str)
{
	while (*str)
	{
		if (!ft_isdigit(*str))
			return (0);
		str++;
	}
	return (1);
}

void ft_exit_error(int flag)
{
	if (flag == NUMERIC_REQUIRED) // bash 끝남
	{
		write(STDERR_FILENO, "exit\n", ft_strlen("exit\n"));
		write(STDERR_FILENO, "numeric argument required\n", ft_strlen("numeric argument required\n"));
		g_global.status = 255;
		exit(255);
	}
	else if (flag == TOO_MANY_ARGUMENTS) // bash 안끝남
	{
		write(STDERR_FILENO, "exit\n", ft_strlen("exit\n"));
		write(STDERR_FILENO, "too many arguments\n", ft_strlen("too many arguments\n"));
		g_global.status = 1;
	}
}

int ft_validate_exit_arg(t_data *parsing_data, int *flag)
{
	int i;

	if (parsing_data->argv[1] && !ft_is_num(parsing_data->argv[1]))
		*flag = NUMERIC_REQUIRED;
	i = 1;
	while (parsing_data->argv[i])
	{
		if (i >= 2 && *flag != NUMERIC_REQUIRED)
		{
			*flag = TOO_MANY_ARGUMENTS;
			break;
		}
		i++;
	}
	return (*flag);
}

void	ft_malloc_exit()
{
	g_global.status = errno;
	perror(NULL);
	exit(errno);
}

void ft_exit(t_data *parsing_data)
{
	int flag;

	flag = NONE_ERR;
	if (parsing_data && ft_validate_exit_arg(parsing_data, &flag))
		ft_exit_error(flag);
	else
	{
		if (parsing_data && parsing_data->argv[1])
		{
			printf("exit \n");
			g_global.status = (unsigned char)ft_atoi(parsing_data->argv[1]);
			exit(ft_atoi(parsing_data->argv[1]));
		}
		else
		{
			printf("exit \n");
			g_global.status = errno;
			exit(errno);
		}
	}
}
