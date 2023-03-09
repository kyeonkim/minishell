/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/02 11:36:23 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/03/09 16:39:26 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// 사용하려면 명령어(awk) 쪽으로 넘어갈 때 없애도록 사용해야함. (echo 로는 그대로 넘겨줘야 함.)
t_data *check_single_quote(t_data *parsing_data)
{
    t_data *temp;
    int i;

    temp = parsing_data;
    while (temp)
    {
        i = 0;
        while (&(temp->argv[i]) && temp->argv[i])
        {
            if (temp->argv[i][0] == '\'' && temp->argv[i][ft_strlen(temp->argv[i]) - 1] == '\'')
                temp->argv[i] = ft_substr(temp->argv[i], 1, ft_strlen(temp->argv[i]) - 2);
            i++;
        }
        temp = temp->next;
    }
    return (parsing_data);
}

void check_builtin(char *line)
{
    if (!ft_strcmp(line, "export"))
        export();
    else if (!ft_strcmp(line, "env"))
        env();
}

int lstsize(t_data *lst)
{
    int count;

    count = 0;
    while (lst)
    {
        count++;
        lst = lst->next;
    }
    return (count);
}

int main()
{
    char *line;
    char *path;
    t_data *parsing_data;

    while (1)
    {
        line = get_line();
        parsing_data = ft_parsing_data(line);
        // while (parsing_data)
        // {
        //     while (parsing_data->rd)
        //     {
        //         printf("%d\n", parsing_data->rd->type);
        //         printf("%s\n", parsing_data->rd->file_name);
        //         parsing_data->rd = parsing_data->rd->next;
        //     }
        //     parsing_data = parsing_data->next;
        // }
        parsing_data = check_single_quote(parsing_data);
        // printf("parsing: %s\n", parsing_data->argv[0]);
        // printf("parsing: %s\n", parsing_data->argv[1]);
        printf("OUT\n");
        if (parsing_data)
            path = ft_make_path(parsing_data->argv[0]);
        ft_excute(path, parsing_data, lstsize(parsing_data));
    }
    return (0);
}