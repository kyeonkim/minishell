/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.kr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/23 17:54:30 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/03/28 21:38:08 by kyeonkim         ###   ########seoul.kr  */
/*                                                                            */
/* ************************************************************************** */

#include "include/minishell.h"

void t_rd_lstadd_back(t_rd **lst, t_rd *new)
{
	t_rd *head;

	if (!(*lst))
		*lst = new;
	else
	{
		head = *lst;
		while (head->next)
			head = head->next;
		head->next = new;
	}
}

void t_data_lstadd_back(t_data **lst, t_data *new)
{
	t_data *head;

	if (!(*lst))
		*lst = new;
	else
	{
		head = *lst;
		while (head->next)
			head = head->next;
		head->next = new;
	}
}

void ft_double_free(char **argv)
{
	int i;

	i = 0;
	while (argv[i])
	{
		free(argv[i]);
		i++;
	}
	free(argv);
}

t_temp_node *ft_quote_add_node(char *str, int is_quote)
{
	t_temp_node *node;

	node = (t_temp_node *)malloc(sizeof(t_temp_node));
	if (!node)
		return (NULL);
	node->str = str;
	node->is_quote = is_quote;
	node->next = NULL;
	return (node);
}

void quote_lstadd_back(t_temp_node **lst, t_temp_node *new)
{
	t_temp_node *temp;

	temp = *lst;
	if (!(*lst) && new)
	{
		*lst = new;
		return;
	}
	else if (!new)
		return;
	while ((*lst)->next)
		*lst = (*lst)->next;
	(*lst)->next = new;
	*lst = temp;
}

int ft_is_quote(char c)
{
	int is_quote;

	if (c == '\'')
		is_quote = SINGLE;
	else
		is_quote = DOUBLE;
	return (is_quote);
}

size_t count_size(char *str, int *flag)
{
	size_t size;

	size = 0;
	while (*str)
	{
		if ((flag[SINGLE] && *str == '\'') || (flag[DOUBLE] && *str == '\"'))
		{
			quote_flag(*str, flag);
			break;
		}
		if (!flag[SINGLE] && !flag[DOUBLE] && (*str == '\'' || *str == '\"'))
			break;
		str++;
		size++;
	}
	return (size);
}

char *trim_env(char const *s, unsigned int start, size_t len)
{
	char *str;
	size_t i;

	if (!s)
		return (NULL);
	if (!len || ft_strlen((char *)s) <= start)
		str = (char *)malloc(sizeof(char));
	else
		str = (char *)malloc(sizeof(char) * (ft_strlen((char *)s) - start + 1));
	if (!str)
		return (NULL);
	i = 0;
	while (i < len && s[start])
		str[i++] = s[start++];
	str[i] = '\0';
	return (str);
}

t_temp_node *ft_divied_quote(char *str, t_temp_node *head)
{
	int flag[2];
	size_t size;
	int is_quote;

	ft_bzero((void *)flag, sizeof(int) * 2);
	while (*str)
	{
		if (!flag[SINGLE] && !flag[DOUBLE] && *str != '\'' && *str != '\"')
		{
			size = count_size(str, flag);
			quote_lstadd_back(&head,
							  ft_quote_add_node(trim_env(str, 0, size), NONE));
			str += size;
		}
		if (*str == '\'' || *str == '\"')
		{
			quote_flag(*str, flag);
			is_quote = ft_is_quote(*str++);
			size = count_size(str, flag);
			quote_lstadd_back(&head,
							  ft_quote_add_node(trim_env(str, 0, size), is_quote));
			str += size + 1;
		}
	}
	return (head);
}

int	ft_check_env_dollar(t_temp_node *p, char *ft_env)
{
	int		i;

	i = 0;
	while (ft_env[i])
	{
		if (ft_env[i] == '$')
		{
			if (!ft_env[i + 1])
			{
				if (p->is_quote == 1)
					return (1);
				if (!p->next)
					return (1);
			}
		}
		i++;
	}
	return (0);
}

char *ft_env_convert(t_temp_node *p, char *ft_env)
{
	t_env *head;

	if (ft_check_env_dollar(p, ft_env))
		return (ft_env);
	head = g_global.custom_env;
	while (head)
	{
		if (!ft_strcmp("$?", ft_env))
		{
			free(ft_env);
			ft_env = ft_itoa(g_global.status);
			return (ft_env);
		}
		if (!ft_strcmp(head->key, ft_env + 1))
		{
			free(ft_env);
			ft_env = ft_strdup(head->value);
			return (ft_env);
		}
		head = head->next;
	}
	free(ft_env);
	ft_env = ft_strdup("\0");
	return (ft_env);
}

int ft_check_env(char c)
{
	if (ft_isalnum(c) || c == '_')
		return (1);
	else
		return (0);
}

int ft_total_size(t_temp_node *p)
{
	int size;
	int end;
	char *ft_env;

	size = 0;
	end = 0;
	ft_env = NULL;
	while (p->str[size] != '$')
		size++;
	end = 1;
	while (p->str[size + end] && ft_check_env(p->str[size + end]))
		end++;
	if (p->str[size + end] == '?' && end == 1)
		end++;
	ft_env = ft_substr(p->str, size, end);
	size += end;
	while (p->str[size])
		size++;
	ft_env = ft_env_convert(p, ft_env);
	size += ft_strlen(ft_env) - end;
	free(ft_env);
	return (size);
}

char *ft_env_convert_process(t_temp_node *p, char *af_s, char *ft_env)
{
	int size;
	int end;
	int i;

	size = -1;
	while (p->str[++size] != '$')
		af_s[size] = p->str[size];
	end = 1;
	while (p->str[size + end] && ft_check_env(p->str[size + end]))
		end++;
	if (p->str[size + end] == '?' && end == 1)
		end++;
	ft_env = ft_substr(p->str, size, end);
	ft_env = ft_env_convert(p, ft_env);
	i = -1;
	while (ft_env[++i])
		af_s[size + i] = ft_env[i];
	size -= 1;
	while (p->str[++size + end])
		af_s[size + i] = p->str[size + end];
	af_s[size + i] = 0;
	free(p->str);
	p->str = NULL;
	free(ft_env);
	return (af_s);
}

char *ft_create_new_argv(t_temp_node *head)
{
	char *new_argv;
	t_temp_node *p;
	char *temp;

	p = head;
	new_argv = NULL;
	while (p)
	{
		if (!new_argv)
			new_argv = ft_strdup(p->str);
		else
		{
			temp = new_argv;
			new_argv = ft_strjoin(new_argv, p->str);
			free(temp);
		}
		p = p->next;
	}
	return (new_argv);
}

void t_temp_node_lstdelone(t_temp_node *lst)
{
	if (!lst)
		return;
	if (lst)
	{
		if (lst->str)
		{
			free(lst->str);
			lst->str = NULL;
		}
		lst->next = NULL;
		free(lst);
		lst = NULL;
	}
}

void t_temp_node_lst_clear(t_temp_node **lst)
{
	t_temp_node *temp;

	if (!(*lst))
		return;
	while (*lst)
	{
		temp = (*lst)->next;
		t_temp_node_lstdelone(*lst);
		*lst = temp;
	}
	*lst = NULL;
}

t_data *ft_new_parsing_node(void)
{
	t_data *new_parsing_node;

	new_parsing_node = (t_data *)malloc(sizeof(t_data));
	if (!new_parsing_node)
		return (NULL);
	ft_bzero(new_parsing_node, sizeof(t_data));
	return (new_parsing_node);
}

int ft_loop_quote(char *str, int i)
{
	char quote_type;

	quote_type = '\'';
	if (str[i] == '\"')
		quote_type = '\"';
	i += 1;
	while (str[i] && str[i] != quote_type)
		i++;
	return (i);
}

int ft_loop_redirection(char *str, int i)
{
	i += 1;
	while (str[i] && (str[i] == '<' || str[i] == '>'))
		i++;
	return (i);
}

t_parse *t_parse_lstnew(char *arg)
{
	t_parse *new_parse_node;

	new_parse_node = (t_parse *)malloc(sizeof(t_parse));
	if (!new_parse_node)
		return (NULL);
	ft_bzero(new_parse_node, sizeof(t_parse));
	new_parse_node->arg = arg;
	return (new_parse_node);
}

void t_parse_lstadd_back(t_parse **lst, t_parse *new)
{
	t_parse *head;

	if (!(*lst))
		*lst = new;
	else
	{
		head = *lst;
		while (head->next)
			head = head->next;
		head->next = new;
	}
}

int ft_loop_start(char *str, int i)
{
	while (str[i] && str[i] == ' ')
		i++;
	return (i);
}

t_parse *ft_make_parse_arg(t_parse *parse_node, char *str, int start, int i)
{
	t_parse *new_parse_node;

	while (str[i])
	{
		while (str[i] && str[i] != ' ' && str[i] != '<' && str[i] != '>')
		{
			if (str[i] == '\'' || str[i] == '\"')
				i = ft_loop_quote(str, i);
			i++;
		}
		if (start == i && (str[i] == '<' || str[i] == '>'))
			i = ft_loop_redirection(str, i);
		if (i)
		{
			new_parse_node = t_parse_lstnew(ft_substr(str, start, i - start));
			if (!new_parse_node)
				return (parse_node);
			t_parse_lstadd_back(&parse_node, new_parse_node);
		}
		start = ft_loop_start(str, i);
		i = start;
	}
	return (parse_node);
}

int ft_get_parse_node_type(char *str)
{
	if (!ft_strcmp(str, "<"))
		return (t_IN);
	else if (!ft_strcmp(str, ">"))
		return (t_OUT);
	else if (!ft_strcmp(str, ">>"))
		return (t_APPEND);
	else if (!ft_strcmp(str, "<<"))
		return (t_HEREDOC);
	else
		return (CMD);
}

int ft_validate_arg(char *arg)
{
	if (ft_strchr(arg, '<') || ft_strchr(arg, '>'))
		return (0);
	return (1);
}

char *ft_make_err_arg(char *arg)
{
	int type;
	int start;
	size_t len;
	int i;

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

t_parse *ft_insert_parse_type(t_parse *parse_node)
{
	t_parse *p;
	int type;

	p = parse_node;
	while (p)
	{
		type = ft_get_parse_node_type(p->arg);
		p->type = type;
		if (type)
		{
			p = p->next;
			if (!p)
			{
				ft_defined_error("bash: syntax error near unexpected token ", NULL);
				return (NULL);
			}
		}
		else
		{
			if (!ft_validate_arg(p->arg))
			{
				ft_defined_error("bash: syntax error near unexpected token ", ft_make_err_arg(p->arg));
				return (NULL);
			}
		}
		p = p->next;
	}
	return (parse_node);
}

t_parse *ft_make_parse_node(char *str)
{
	t_parse *parse_node;

	parse_node = NULL;
	parse_node = ft_make_parse_arg(parse_node, str, 0, 0);
	parse_node = ft_insert_parse_type(parse_node);
	return (parse_node);
}

t_rd *t_rd_lstnew(t_parse *p)
{
	t_rd *new_rd_node;

	new_rd_node = (t_rd *)malloc(sizeof(t_rd));
	if (!new_rd_node)
		return (NULL);
	ft_bzero(new_rd_node, sizeof(t_rd));
	new_rd_node->type = p->type;
	new_rd_node->argument = ft_strdup(p->next->arg);
	return (new_rd_node);
}

t_data *ft_process_redirection(t_data *new_parsing_node, t_parse *parse_node)
{
	t_parse *p;
	t_rd *new_rd_node;

	p = parse_node;
	while (p)
	{
		if (p->type)
		{
			new_rd_node = t_rd_lstnew(p);
			t_rd_lstadd_back(&new_parsing_node->rd, new_rd_node);
			p = p->next->next;
		}
		else
			p = p->next;
	}
	return (new_parsing_node);
}

int		ft_env_dollar_count(char *str)
{
	int		i;
	int		count;

	i = 0;
	count = 0;
	while (str[i])
	{
		if (str[i] == '$')
			count++;
		i++;
	}
	return (count);
}

t_temp_node *ft_find_env(t_temp_node *head)
{
	t_temp_node *p;
	int total_size;
	char *str;
	int	count;

	p = head;
	while (p)
	{
		if (p->is_quote)
		{
			count = ft_env_dollar_count(p->str);
			while (count)
			{
				total_size = ft_total_size(p);
				str = (char *)malloc(sizeof(char) * (total_size + 1));
				p->str = ft_env_convert_process(p, str, NULL);
				count--;
			}
		}
		p = p->next;
	}
	return (head);
}

t_parse *ft_quota_env_convert(t_parse *parse_node)
{
	t_parse *p;
	t_temp_node *head;

	head = NULL;
	p = parse_node;
	while (p)
	{
		head = ft_divied_quote(p->arg, head);
		head = ft_find_env(head);
		free(p->arg);
		p->arg = ft_create_new_argv(head);
		t_temp_node_lst_clear(&head);
		p = p->next;
	}
	return (parse_node);
}

int t_parse_lstsize(t_parse *parse_node)
{
	t_parse *p;
	int size;

	p = parse_node;
	size = 0;
	while (p)
	{
		if (p->type)
			p = p->next->next;
		else
		{
			size++;
			p = p->next;
		}
	}
	return (size);
}

char **ft_make_argv(t_parse *parse_node)
{
	t_parse *p;
	char **new_argv;
	int lst_size;

	lst_size = t_parse_lstsize(parse_node);
	if (!lst_size)
		return (0);
	new_argv = (char **)malloc(sizeof(char *) * (lst_size + 1));
	if (!new_argv)
		return (NULL);
	p = parse_node;
	lst_size = 0;
	while (p)
	{
		if (p->type)
			p = p->next->next;
		else
		{
			new_argv[lst_size++] = ft_strdup(p->arg);
			p = p->next;
		}
	}
	new_argv[lst_size] = NULL;
	return (new_argv);
}

void t_parse_lst_delone(t_parse *lst)
{
	if (!lst)
		return;
	if (lst)
	{
		if (lst->arg)
		{
			free(lst->arg);
			lst->arg = NULL;
		}
		lst->next = NULL;
		free(lst);
		lst = NULL;
	}
}

void t_parse_lstclear(t_parse **lst)
{
	t_parse *temp;

	if (!(*lst))
		return;
	while (*lst)
	{
		temp = (*lst)->next;
		t_parse_lst_delone(*lst);
		*lst = temp;
	}
	*lst = NULL;
}

t_data *ft_parse(char *str)
{
	t_data *new_parsing_node;
	t_parse *parse_node;

	new_parsing_node = ft_new_parsing_node();
	if (!new_parsing_node)
		return (NULL);
	parse_node = ft_make_parse_node(str);
	parse_node = ft_quota_env_convert(parse_node);
	if (!parse_node)
	{
		free(new_parsing_node);
		return (NULL);
	}
	if (ft_strchr(str, '<') || ft_strchr(str, '>'))
		new_parsing_node = ft_process_redirection(new_parsing_node, parse_node);
	if (!new_parsing_node)
	{
		free(new_parsing_node);
		return (NULL);
	}
	new_parsing_node->argv = ft_make_argv(parse_node);
	t_parse_lstclear(&parse_node);
	return (new_parsing_node);
}

t_data *ft_parsing_process(char *line)
{
	t_data *parsing_node;
	t_data *new_parsing_node;
	char **strs;
	int i;

	if (!(*line))
		return (NULL);
	strs = upd_split(line, '|');
	if (!strs)
		return (NULL);
	parsing_node = NULL;
	i = 0;
	while (strs[i])
	{
		new_parsing_node = ft_parse(strs[i]);
		if (!new_parsing_node)
		{
			ft_double_free(strs);
			return (NULL);
		}
		t_data_lstadd_back(&parsing_node, new_parsing_node);
		i++;
	}
	ft_double_free(strs);
	return (parsing_node);
}

char	*ft_find_path(char **env_path, char *cmd)
{
	char	*path;
	char	*temp;
	int		i;

	i = 0;
	path = NULL;
	while (env_path[i])
	{
		temp = ft_strjoin(env_path[i], "/");
		path = ft_strjoin(temp, cmd);
		free(temp);
		if (!access(path, F_OK))
			return (path);
		free(path);
		path = NULL;
		i++;
	}
	return (path);
}

void	t_data_lst_delone(t_data *lst)
{
	if (!lst)
		return ;
	if (lst)
	{
		if (lst->argv)
			ft_double_free(lst->argv);
		lst->next = NULL;
		free(lst);
		lst = NULL;
	}
}

void	t_data_lstclear(t_data **lst)
{
	t_data	*temp;

	if (!(*lst))
		return ;
	while (*lst)
	{
		temp = (*lst)->next;
		t_data_lst_delone(*lst);
		*lst = temp;
	}
	*lst = NULL;
}

t_data	*ft_path(t_data *parsing_data)
{
	char	*get_env_path;
	char	**env_path;
	t_data	*p;

	get_env_path = getenv("PATH");
	env_path = upd_split(get_env_path, ':');
	if (!env_path)
	{
		t_data_lstclear(&parsing_data);
		return (NULL);
	}
	p = parsing_data;
	while (p)
	{
		p->path = ft_find_path(env_path, p->argv[0]);
		p = p->next;
	}
	ft_double_free(env_path);
	return (parsing_data);
}

char *ft_get_line(void)
{
	char *line;

	line = readline("minishell> ");
	if (!line)
	{
		ft_putstr_fd("\x1b[1A", STDOUT_FILENO);
		ft_putstr_fd("\033[11C", STDOUT_FILENO);
		ft_exit(NULL);
	}
	if (line)
		add_history(line);
	return (line);
}
