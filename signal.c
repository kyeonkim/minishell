#include "include/minishell.h"

// void	init_rl_catch_signals(void)
// {
//     extern int  rl_catch_signals;

//     rl_catch_signals = 0;
// }

void	sig_handler(int signum)
{
    if (signum == SIGINT)
    {
		write(STDOUT_FILENO, "\n", 1);
        rl_on_new_line();
        rl_replace_line("", 1);
        rl_redisplay();
    }
}