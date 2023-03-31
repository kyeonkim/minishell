#include "minishell.h"

// ft_env 일 때는 =이 있는 것만 포함하여 출력해야함.
int	ft_env(t_env *custom_env, char **argv)
{
	t_env *temp;
	int	i;

	temp = custom_env;
	i = 1;
	while (argv[i])
	{
		if (ft_strcmp(argv[i], "env"))
		{
			ft_putstr_fd("minishell: env: ", STDERR_FILENO);
			ft_putstr_fd(argv[i], STDERR_FILENO);
			ft_putstr_fd(": No such file or directory\n", STDERR_FILENO);
			return (127);
		}
		i++;
	}
	while (temp)
	{
		if (temp->key && ft_strchr(temp->content, '='))
			printf("%s\n", temp->content);
		temp = temp->next;
	}
	return (0);
}