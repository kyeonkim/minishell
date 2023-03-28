#include "include/minishell.h"

static int ft_valid_data(char *str)
{
	if (ft_isdigit(*str)) // 첫 번째 문자가 숫자인지 검사
		return (1);
	while (*str && *str != '=')
	{
		if (!ft_isalnum(*str) && *str != '_')
			return (1);
		str++;
	}
	return (0);
}

void ft_free_env(t_env *env)
{
	free(env->content);
	free(env->key);
	free(env->value);
	env->key = NULL;
	env->value = NULL;
	env->content = NULL;
	free(env);
}

void ft_change_value(t_env **lst, t_env *new)
{
	free((*lst)->value);
	free((*lst)->content);
	(*lst)->value = ft_strdup(new->value);
	(*lst)->content = ft_strdup(new->content);
	ft_free_env(new);
}

void env_lstadd_back(t_env **lst, t_env *new)
{
	t_env *temp;

	temp = *lst;
	if (!(*lst) && new)
	{
		*lst = new;
		return;
	}
	else if (!new)
		return;
	while ((*lst)->next)
	{
		if (!ft_strcmp((*lst)->key, new->key))
		{
			ft_change_value(lst, new);
			*lst = temp;
			return;
		}
		*lst = (*lst)->next;
	}
	(*lst)->next = new;
	*lst = temp;
}

t_env *env_lstnew(char *content)
{
	t_env *new_node;
	char *temp;

	new_node = (t_env *)malloc(sizeof(t_env));
	if (!new_node)
		return (NULL);
	temp = ft_strchr(content, '=');
	new_node->content = ft_strdup(content);
	new_node->key = ft_substr(content, 0, temp - content);
	new_node->value = ft_substr(content, temp - content + 1, ft_strlen(content) - (temp - content));
	new_node->next = NULL;
	return (new_node);
}

t_env *ft_merge(t_env *left, t_env *right)
{
    t_env *result = NULL;
    
    if (left == NULL)
        return right;
    else if (right == NULL)
        return left;
    if (ft_strcmp(left->key, right->key) <= 0)
	{
        result = left;
        result->next = ft_merge(left->next, right);
    } 
	else
	{
        result = right;
        result->next = ft_merge(left, right->next);
    }
    return result;
}

void ft_mergesort(t_env **headRef) 
{
    t_env *head = *headRef;
    t_env *left;
    t_env *right;
    
    if (head == NULL || head->next == NULL)
        return;
    t_env *slow = head;
    t_env *fast = head->next;
    while (fast != NULL) 
	{
        fast = fast->next;
        if (fast != NULL)
		{
            slow = slow->next;
            fast = fast->next;
        }
    }
    left = head;
    right = slow->next;
    slow->next = NULL;
    ft_mergesort(&left);
    ft_mergesort(&right);
    *headRef = ft_merge(left, right);
}

void	ft_print_env(t_env *new_list)
{
	t_env *temp;

	while (new_list)
	{
		printf("declare -x %s", new_list->key);
		if (ft_strchr(new_list->content, '='))
		{
			printf("=");
			printf("\"%s\"\n", new_list->value);
		}
		else
			printf("\n");
		temp = new_list;
		new_list = new_list->next;
		free(temp);
	}
}

t_env	*ft_duplicate_list()
{
	t_env *origin_list;
	t_env *new_list;
	t_env *new_node;

	origin_list = g_global.custom_env;
	new_list = NULL;
	while (origin_list)
	{
		new_node = env_lstnew(origin_list->content);
		env_lstadd_back(&new_list, new_node);
		origin_list = origin_list->next;
	}
	return (new_list);
}

// 환경 변수 명에는 숫자, 문자, _ 를 제외하고 포함될 수 없다.
void ft_export(t_data *parsing_data)
{
	int		i;
	t_env	*new_node;
	t_env	*new_list;

	i = 1;
	while (parsing_data->argv[i])
	{
		if (ft_valid_data(parsing_data->argv[i]))
		{
			g_global.status = 1;
			ft_putstr_fd("bash: export: ", STDERR_FILENO);
			ft_putstr_fd(parsing_data->argv[i], STDERR_FILENO);
			ft_putstr_fd(": not a valid identifier\n", STDERR_FILENO);
			return ;
		}
		new_node = env_lstnew(parsing_data->argv[i]);
		env_lstadd_back(&g_global.custom_env, new_node);
		i++;
	}
	if (i == 1)
	{
		new_list = ft_duplicate_list();
		ft_mergesort(&new_list);
		ft_print_env(new_list);
	}
}