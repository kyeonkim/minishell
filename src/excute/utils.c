#include "minishell.h"

char	**ft_list_to_arr(t_env *envp)
{
	char	**temp_arr;
	int		i;

	temp_arr = (char **)malloc(sizeof(char *) * (t_env_lstsize(envp) + 1));
	if (!temp_arr)
		ft_malloc_exit();
	i = 0;
	while (envp)
	{
		temp_arr[i] = ft_strdup(envp->content);
		envp = envp->next;
		i++;
	}
	temp_arr[i] = NULL;
	return (temp_arr);
}

void	ft_tolower_env(char *str)
{
	while (*str)
	{
		if (*str >= 'A' && *str <= 'Z')
			*str += 32;
		str++;
	}
}

void	ft_check_path(char *path, t_data *parsing_data)
{
	if (access(path, F_OK) == -1)
	{
		ft_putstr_fd(parsing_data->argv[0], 2);
		ft_putstr_fd(": command not found\n", 2);
		g_exit_state = 127;
		exit(127);
	}
	else if (access(path, X_OK) == -1)
	{
		perror(parsing_data->argv[0]);
		g_exit_state = errno;
		exit(errno);
	}
}