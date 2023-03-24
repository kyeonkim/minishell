#include "include/minishell.h"

void test_print_cmd(t_data *parsing_data)
{
    t_data  *p;
    int i;

    printf("\n===============test_cmd_print================\n");
    p = parsing_data;
    while (p)
    {
        i = 0;
        if (p->argv)
        {
            while (p->argv[i])
            {
                printf("parsing_data->argv[%d] : %s\n", i, p->argv[i]);
                i++;
            }
        }
        printf("parsing_data->path : %s\n", p->path);
        p = p->next;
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

void test_print_t_temp_node(t_temp_node *head)
{
    t_temp_node *p;

    p = head;
    while (p)
    {
        printf("is_quote : %d, str : %s\n", p->is_quote, p->str);
        p = p->next;
    }
}

void test_print_parse_node(t_parse *parse_node)
{
    t_parse *p;
    
    p = parse_node;
    while (p)
    {
        printf("parse_node\n");
        printf("\t│\n");
        printf("\t│\n");
        printf("\t┗── arg : %s\n", p->arg);
        printf("\t┗── type : %d\n", p->type);
        p = p->next;
    }
}