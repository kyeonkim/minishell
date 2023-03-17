#include "include/minishell.h"

void test_print_cmd(t_data *parsing_data)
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

void test_print_redirection(t_data *parsing_data)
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

void test_print_loop_str(char **str)
{
    int i;

    i = 0;
    while (str[i])
    {
        printf("i : %d, str : %s\n", i, str[i]);
        i++;
    }
}