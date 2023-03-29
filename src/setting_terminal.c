#include "minishell.h"

struct termios	ft_set_termios()
{
	struct termios termios_setting;

	tcgetattr(STDIN_FILENO, &termios_setting);
	termios_setting.c_lflag &= ~ECHOCTL;
	tcsetattr(STDIN_FILENO, TCSANOW, &termios_setting);
	return (termios_setting);
}

void	ft_reset_termios(struct termios *termios_setting)
{
	termios_setting->c_lflag |= ECHOCTL;
	tcsetattr(STDIN_FILENO, TCSANOW, termios_setting);
}