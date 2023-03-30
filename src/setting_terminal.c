#include "minishell.h"

void	ft_set_termios(void)
{
	struct termios termios_setting;

	tcgetattr(STDIN_FILENO, &termios_setting);
	termios_setting.c_lflag &= ~ECHOCTL;
	tcsetattr(STDIN_FILENO, TCSANOW, &termios_setting);
}

void	ft_reset_termios(void)
{
	struct termios termios_setting;

	tcgetattr(STDIN_FILENO, &termios_setting);
	termios_setting.c_lflag |= ECHOCTL;
	tcsetattr(STDIN_FILENO, TCSANOW, &termios_setting);
}