#include "include/minishell.h"
#include <sys/wait.h>

// $ 랑 쿼터 처리해야함.
void    echo(t_data *parsing_data)
{
    int     i;

    i = 1;
    // printf("parsing_data : %s\n", parsing_data->argv[i]);
    if (!parsing_data->argv[i])
        printf("\n");
    while (parsing_data->argv[i])
    {
        printf("%s ", parsing_data->argv[i]);
        i++;
    }
    char *get_env = getenv("PATH");

    printf("get_env : %s\n", get_env);
	printf("status : %d\n", g_global.status);
    printf("\n");
}