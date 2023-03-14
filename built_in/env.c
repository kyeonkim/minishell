#include "../include/minishell.h"

void    env()
{
    extern char **environ;
    int         i;
    
    i = 0;
    while (environ[i])
    {
        printf("%s\n", environ[i]);
        i++;
    }
}