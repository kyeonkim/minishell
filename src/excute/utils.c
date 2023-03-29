#include "minishell.h"

char	**ft_list_to_arr(t_env *envp)
{
	char	**temp_arr;
	int		i;

	temp_arr = (char **)malloc(sizeof(char *) * (t_env_lstsize(envp) + 1));
	if (!temp_arr)
		return (NULL);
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