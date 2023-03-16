#include "include/minishell.h"

void cd(t_data* parsing_data)
{
    int ret_val;

    ret_val = chdir(parsing_data->argv[1]);
    if (ret_val == 0) 
        printf("Directory changed successfully.\n");
    else
        printf("Failed to change directory.\n");
}