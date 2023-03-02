/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/02 11:36:23 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/03/02 18:54:58 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int main()
{
    char *line;
    char *path;
    t_data *parsing_data;
    extern char **environ;
    int i;

    while (1)
    {
        line = get_line();
        if (!ft_strncmp("export", line, ft_strlen("export")))
        {
            for (i = 0; environ[i]; i++) 
                printf("%s\n", environ[i]); // ascii 순서로 정렬 필요
        }
        parsing_data = ft_parsing_data(line);
        if (parsing_data)
            path = ft_make_path(parsing_data->argv[0]);
        ft_excute(path, parsing_data);
    }
    return (0);
}