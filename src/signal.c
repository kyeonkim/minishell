#include "minishell.h"

void	sig_handler(int signum)
{
    if (signum == SIGINT)
    {
		  // g_global.status = 1;
      g_exit_state = 1;
		  write(STDOUT_FILENO, "\n", 1);
      rl_on_new_line();
      rl_replace_line("", 1);
      rl_redisplay();
    }
}

// void	sig_handler(int signum)
// {
//     if (signum == SIGINT)
//     {
// 		  g_global.status = 1;
// 		  write(STDOUT_FILENO, "\n", 1);
//       rl_on_new_line();
//       rl_replace_line("", 1);
//       rl_redisplay();
//     }
// }

void	sig_handler_quit(int signum)
{
    if (signum == SIGQUIT)
    {
		// g_global.status = 131;
    g_exit_state = 131;
		ft_putstr_fd("Quit: 3\n", STDOUT_FILENO);
		exit(131);
    }
}