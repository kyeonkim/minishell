#include "minishell.h"

void ft_pipe(int *filedes)
{
	if (pipe(filedes) == -1)
	{
		perror(NULL);
		g_exit_state = errno;
		exit(errno);
	}
}

void	ft_execve(char *path, t_data *parsing_data, t_env *envp)
{
	char **lst_envp;

	ft_reset_termios();
	signal(SIGQUIT, SIG_DFL);
	lst_envp = ft_list_to_arr(envp);
	if (!parsing_data->argv)
		exit(EXIT_SUCCESS);
	ft_check_path(path, parsing_data);
	if (execve(path, parsing_data->argv, lst_envp) == -1)
	{
		perror(NULL);
		exit(errno);
	}
}

// 대소문자 구분 X : ft_echo, ft_pwd, ft_env
int ft_check_built_in(t_data *parsing_data)
{
	char *str;
	int is_built_in;

	if (!parsing_data->argv)
		return (0);
	str = ft_strdup(parsing_data->argv[0]);
	ft_tolower_env(str);
	is_built_in = 0;
	if (!ft_strcmp(parsing_data->argv[0], "export"))
		is_built_in = 1;
	else if (!ft_strcmp(str, "env"))
		is_built_in = 1;
	else if (!ft_strcmp(str, "echo"))
		is_built_in = 1;
	else if (!ft_strcmp(parsing_data->argv[0], "cd"))
		is_built_in = 1;
	else if (!ft_strcmp(parsing_data->argv[0], "exit"))
		is_built_in = 1;
	else if (!ft_strcmp(str, "pwd"))
		is_built_in = 1;
	else if (!ft_strcmp(parsing_data->argv[0], "unset"))
		is_built_in = 1;
	free(str);
	return (is_built_in);
}

// 대소문자 구분 X : ft_echo, ft_pwd, ft_env
void ft_excute_built_in(t_data *parsing_data, t_env *custom_env)
{
	char *str;

	if (!parsing_data->argv)
		return;
	str = ft_strdup(parsing_data->argv[0]);
	ft_tolower_env(str);
	if (!ft_strcmp(parsing_data->argv[0], "export"))
		g_exit_state = ft_export(parsing_data, custom_env);
	else if (!ft_strcmp(str, "env"))
		g_exit_state = ft_env(custom_env);
	else if (!ft_strcmp(str, "echo"))
		g_exit_state = ft_echo(parsing_data);
	else if (!ft_strcmp(parsing_data->argv[0], "cd"))
		g_exit_state = ft_cd(parsing_data, custom_env);
	else if (!ft_strcmp(parsing_data->argv[0], "exit"))
		ft_exit(parsing_data);
	else if (!ft_strcmp(str, "pwd"))
		g_exit_state = ft_pwd();
	else if (!ft_strcmp(parsing_data->argv[0], "unset"))
		g_exit_state = ft_unset(parsing_data, custom_env);
	free(str);
}

void sig_handler_child(int signum)
{
	if (signum == SIGINT)
	{
		write(1 ,"aaa\n", 4);
	}
}

void ft_excute(t_data *parsing_data, int size, t_env *envp)
{
	pid_t		pid;
	int			filedes[2];
	t_exec_vars	e_vars;

	e_vars.prev_fd = -1;
	e_vars.t_size = size;
	while (size-- && e_vars.t_size)
	{
		if (size)
			ft_pipe(filedes);
		// 이 부분에서 heredoc 실행하여 데이터만 다른 파이프에 넣어둔다. - kyeonkim
		if (parsing_data->is_heredoc)
			ft_heredoc_parents(parsing_data->rd, e_vars.filedes_here);
		pid = fork();
		if (!pid && !size)
			ft_sub_process_end(parsing_data, e_vars.prev_fd, envp, e_vars.filedes_here);
		else if (!pid)
			ft_sub_process(parsing_data, filedes, &e_vars, envp);
		else
			e_vars.t_size = ft_main_process(&parsing_data, filedes, size, &e_vars);
	}
	e_vars.t_size++;
	while (--e_vars.t_size)
		ft_wait();
}