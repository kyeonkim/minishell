#include "include/minishell.h"

void test_cmd_print(t_data *parsing_data)
{
    int i;

    printf("\n===============test_cmd_print================\n");
    while (parsing_data)
    {
        i = 0;
        if (parsing_data->argv)
        {
            while (parsing_data->argv[i])
            {
                printf("parsing_data->argv[%d] : %s\n", i, parsing_data->argv[i]);
                i++;
            }
        }
        printf("parsing_data->path : %s\n", parsing_data->path);
        parsing_data = parsing_data->next;
        printf("\n");
    }
    printf("\n");
}

void test_redirection_print(t_data *parsing_data)
{
    t_rd *head;

    printf("\n===============test_redirection_print================\n");
    while (parsing_data)
    {
        head = parsing_data->rd;
        while (head)
        {
            if (head->argument)
            {
                printf("parsing_data->rd->type : %d\n", head->type);
                printf("parsing_data->rd->argument : %s\n", head->argument);
            }
            head = head->next;
        }
        parsing_data = parsing_data->next;
        printf("\n");
    }
    printf("\n");
}