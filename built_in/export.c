#include "../include/minishell.h"

void swap(char **s1, char **s2)
{
    char *temp;

    temp = *s1;
    *s1 = *s2;
    *s2 = temp;
}

char    **sort_export(char **environ)
{
    int i;
    int j;

    i = 0;
    while (environ[i])
    {
        j = i + 1;
        while (environ[j])
        {
            if (ft_strcmp(environ[i], environ[j]) > 0)
                swap(&(environ[i]), &(environ[j]));
            j++;
        }                    
        i++;
    }
    i = 0;
    return (environ);
}

void    export()
{
    extern char **environ;
    int         i;
    
    environ = sort_export(environ);
    i = 0;
    while (environ[i])
    {
        printf("%s\n", environ[i]);
        i++;
    }
}